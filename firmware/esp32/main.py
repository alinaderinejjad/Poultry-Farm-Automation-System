import network
import socket
import machine
from machine import Pin, I2C,Timer,SPI
import ujson
import time
import ssd1306


# === CONFIGURATION ===
from config import SSID, PASSWORD, API_USER, API_PASS
errls=[]
s_errls=[]
shortupdate_tasks_flag=False
s_time_flag=False
l_time_flag=False
s=None
shortupdate_tasks_phase=0


# HSPI configuration (SPI mode 0, 10 kHz).

# SCK  = GPIO 14
# MOSI = GPIO 13
# MISO = GPIO 12
# CS   = GPIO 15


spi = SPI(1, baudrate=10000, polarity=0, phase=0, sck=Pin(14), mosi=Pin(13), miso=Pin(12))
# Software-controlled chip select on GPIO 15.
cs = Pin(15, Pin.OUT)
cs.value(1)  # Idle state: chip select high.


i2c = I2C(scl=Pin(5), sda=Pin(4), freq=100000)
last_lcd = {}
display = ssd1306.SSD1306_I2C(128, 64, i2c)
display.contrast(255)
display.text('Status=ok', 0, 0, 1)
display.text('', 0, 8, 1)
display.text('', 0, 16, 1)
display.text('Jet=ON', 0, 24 , 1)
display.text('Th=ON', 0, 32, 1)
display.text('Error Status:', 0, 40, 1)
display.text('1_2_3', 0, 48, 1)
display.text('', 0, 56, 1)
display.show()


jet_active_led=machine.Pin(25, machine.Pin.OUT)  # Yellow indicator.
unit_heartbeat_led=machine.Pin(32, machine.Pin.OUT)  # Blue heartbeat indicator.
unit_heartbeat_signal=machine.Pin(22, machine.Pin.OUT)  # Heartbeat output to STM32.
fault_led=machine.Pin(25, machine.Pin.OUT)  # Red fault indicator; shares GPIO 25 with the other status outputs in this prototype.
ok_led=machine.Pin(25, machine.Pin.OUT)  # Green status indicator; shares GPIO 25 in this prototype.
wifi_led=machine.Pin(33, machine.Pin.OUT)  # Wi-Fi indicator.
buzzer=machine.Pin(26, machine.Pin.OUT)
outrem_pins={"jet command":1,"siren":1,"res":1}
outrem_pins_translation={1:"jet command",2:"siren",3:"res",4:"res",5:"res",6:"res"}


error_reset_pin= machine.Pin(18, machine.Pin.IN)
obay_pin=machine.Pin(23, machine.Pin.IN)
inprem_pins={"thermostat":0,"jet_status":0,"jet_fault":0,"stm_obedience":obay_pin.value(),"res":0}
inprem_pins_translation={1:"thermostat",2:"jet_status",3:"jet_fault",4:"res",5:"res"}

# === HELPER FUNCTIONS ===
def send_response(conn, code, content, content_type="application/json"):
    conn.send("HTTP/1.1 {} OK\r\n".format(code))
    conn.send("Content-Type: {}\r\n\r\n".format(content_type))
    conn.send(content+ "\r\n")


def parse_request(request):
    try:
        header, body = request.split("\r\n\r\n", 1)
    except ValueError:
        header = request
        body = ""
    lines = header.split("\r\n")
    method, path, _ = lines[0].split()
    return method, path, body


def authenticate(body):
    try:
        data = ujson.loads(body)
        return (data.get("user") == API_USER and data.get("pass") == API_PASS)
    except:
        return False


# === ROUTES ===
def handle_status(conn, body):
    if not authenticate(body):
        send_response(conn, 401, '{"error":"unauthorized"}')
        return
    else:
        output_dict = outrem_pins
        input_dict = inprem_pins

        data={"input":input_dict,"output":output_dict}
        send_response(conn, 200, ujson.dumps(data))


def handle_control(conn, body):
    # Validate API credentials.
    if not authenticate(body):
        send_response(conn, 401, '{"error":"unauthorized"}')
        return

    try:

        data = ujson.loads(body)

        for key in data.keys():
            if key in outrem_pins:
                try:
                    outrem_pins[key]=int(data[key])
                except ValueError:
                    print(f"Invalid value for {key}")
            else:

                print("Unknown pin:", key)

        send_response(conn, 200, '{"status":"ok"}')

    except Exception as e:
        send_response(conn, 400, ujson.dumps({"error": str(e)}))


def handle_login(conn, body):
    if authenticate(body):
        send_response(conn, 200, '{"login":"ok"}')
    else:
        send_response(conn, 401, '{"login":"failed"}')


# Update the local indicator and STM32 heartbeat.
def heartbeat(f=1):
    if f==0:
        unit_heartbeat_led.value(0)
    else:
        unit_heartbeat_led.value(not unit_heartbeat_led.value())
    unit_heartbeat_signal.value(not unit_heartbeat_signal.value())  # Toggle the STM32 heartbeat output.
    print("Heartbeat sent to STM")


def send_log(e):
    # Reserved interface for server-side logging; no transmission is performed.
    return


def wait_for_wifi(timeout=10):
    # Local heartbeat continues while waiting for the network connection.
    print("Connecting to WiFi", end="")
    while not wlan.isconnected():
        print(".", end="")
        time.sleep_ms(100)  # Connection polling interval.
        heartbeat(1)
        update_lcd()
        update_led()
    print("\nConnected:", wlan.ifconfig())
    wifi_led.value(1)


def update_lcd():
    global last_lcd

    state = {
        "wifi": wlan.isconnected(),
        "jet": outrem_pins["jet command"],
        "therm": inprem_pins["thermostat"],
        "err": len(errls)
    }

    if state == last_lcd:
        return  # Redraw only when the display state changes.

    last_lcd = state.copy()
    display.fill(0)  # Clear the display.
    time.sleep_ms(0)
    # Network status and IP address.
    if 1 in errls:
        display.text('WiFi: Down', 0, 0, 1)
    else:
        display.text(wlan.ifconfig()[0], 0, 0, 1)


    # Heater command state.
    jet_state = "ON" if outrem_pins["jet command"] else "OFF"
    display.text(f'Jet: {jet_state}', 0, 8, 1)

    # Thermostat state.
    th_state = "Active" if inprem_pins["thermostat"] else "Idle"
    display.text(f'Therm: {th_state}', 0, 16, 1)

    # Fault summary.
    if len(errls) > 0:
        display.text(f'Errors: {len(errls)}', 0, 24, 1)
        display.text(f'Last: {errls[-1]}', 0, 32, 1)
    else:
        display.text('System: OK', 0, 24, 1)

    display.show()
    time.sleep_ms(0)


# === MAIN SERVER LOOP ===
def start_server():
    global s
    global s_time_flag
    global l_time_flag

    heartbeat(1)
    time.sleep_ms(200)
    try:
        if not wlan.isconnected():  wait_for_wifi()

        esp_ip = wlan.ifconfig()[0]
        addr = socket.getaddrinfo(esp_ip, 80)[0][-1]

        try:
            s.close()
            s=None
        except:
            pass
        s = socket.socket()
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        s.bind(addr)
        s.listen(1)
        print("Listening on", addr)
        s.settimeout(2)
    except Exception as e:
        print (e)
        raise Exception ("40")

    while wlan.isconnected():
        # Process periodic tasks before accepting requests.
        manage_exception()
        heartbeat(1)
        if s_time_flag:
            s_time_flag=False
            shortupdate_tasks()

        if l_time_flag:
            l_time_flag=False
            longupdate_tasks()


        try:
            conn, addr = s.accept()
            conn.settimeout(1)
        except Exception as e:
            if "ETIMEDOUT".lower() in str(e).lower():
                continue
            else:
                raise Exception ("1")
        try:
            request = conn.recv(1024).decode()
        except OSError as e:
            if e.args[0] == 110:  # ETIMEDOUT
                print("Client Connected but sent nothing, moving on")
                conn.close()
                continue


        if not request:
            conn.close()
            continue

        method, path, body = parse_request(request)
        print(method, path)

        if path == "/status" and method == "GET":
            handle_status(conn,body)
        elif path == "/relay" and method == "POST":
            handle_control(conn, body)
        elif path == "/login" and method == "POST":
            handle_login(conn, body)
        else:
            send_response(conn, 404, '{"error":"not found"}')

        conn.close()
    s.close()
    raise Exception("1")


# Exercise the configured indicators and buzzer during startup.
def startup_routin():
    jet_active_led.value(1)
    unit_heartbeat_led.value(1)
    fault_led.value(1)
    ok_led.value(1)
    wifi_led.value(1)
    buzzer.value(1)

    time.sleep(1)

    jet_active_led.value(0)
    unit_heartbeat_led.value(0)
    fault_led.value(0)
    ok_led.value(0)
    wifi_led.value(0)
    buzzer.value(0)


def fault_signal(f=1):
    buzzer.value(f)
    fault_led.value(f)
    ok_led.value(not f)


def manage_exception():
    if len(errls)>0:
        if int(errls[-1])<20:
            fault_signal(1)
        if int(errls[-1])==1:
            pass
        else:
            print("bug")
            machine.reboot()
    else:
        return


def update_error_status():
    if len(errls)==0:
        fault_signal(0)
        return
    else:
        for err in errls:
            if err not in s_errls:
                if is_error_solved( err ):
                    errls.remove(err)


def is_error_solved(errcode):
    # Prototype placeholder; no fault-specific recovery check is performed.
    return True


# Timer 0 callback: 3-second interval.
def timer0_irq(t):
    global s_time_flag
    s_time_flag=True


# Timer 1 callback: 5-second interval.
def timer1_irq(t):
    global l_time_flag
    l_time_flag=True


def update_led():
    # Indicate active faults.
    if len(errls) > 0:
        fault_led.value(not fault_led.value())
    else:
        fault_led.value(0)

    # Reflect the requested heater command.
    jet_active_led.value(outrem_pins["jet command"])

def talk_to_stm():
        local_eror_list=[]
        print("Reading from STM:",end=" ")
        for i in sorted(inprem_pins_translation):
            try:
                cs.value(0)
                spi.write(b'r')
                spi.write(bytes([i]))

                resp=spi.read(1)  # Reading clocks the third byte of the SPI frame.
                if resp:
                    inprem_pins[inprem_pins_translation[i]] = resp[0]


            except Exception as e:
                local_eror_list.append(str(e))
                print(str(e))
            finally:
                cs.value(1)
                time.sleep_ms(100)

        if len(local_eror_list)>0:
            print("encountered error")
        else:
            print("Read successfully")


        local_eror_list.clear()
        print("Writing to STM:",end=" ")
        for i in sorted(outrem_pins_translation):
            try:
                temp=outrem_pins[    outrem_pins_translation[i]  ]
                cs.value(0)
                spi.write(b'w')
                spi.write(bytes([i]))
                spi.write(bytes([temp]))

            except Exception as e:
                local_eror_list.append(str(e))
            finally:
                cs.value(1)
                time.sleep_ms(100)

        if len(local_eror_list)>0:
            print("encountered error")
        else:
            print("Written successfully")


def longupdate_tasks():
    update_error_status()


def shortupdate_tasks():
    global shortupdate_tasks_phase
    # Rotate through periodic tasks, one task per cycle.
    if shortupdate_tasks_phase == 0:
        talk_to_stm()
    elif shortupdate_tasks_phase == 1:
        update_lcd()
    elif shortupdate_tasks_phase == 2:
        update_led()
    elif shortupdate_tasks_phase == 3:
        update_error_status()

    shortupdate_tasks_phase = (shortupdate_tasks_phase + 1) % 4

# === CONNECT TO WIFI ===
timer0 = Timer(0)
timer1 = Timer(1)
timer0.init(period=3000, mode=Timer.PERIODIC, callback=timer0_irq)
timer1.init(period=5000, mode=Timer.PERIODIC, callback=timer1_irq)


wlan = network.WLAN(network.STA_IF)
wlan.active(True)
wlan.connect(SSID, PASSWORD)
print("Connecting to WiFi", end="")
errls.append(1)  # Initial network status.
while not wlan.isconnected():
    print(".", end="")
    heartbeat(1)
    time.sleep_ms(100)  # Connection polling interval.
    update_lcd()
    update_led()
print("\nConnected:", wlan.ifconfig())
wifi_led.value(1)


# Application loop and exception handling.
while True:
    try:
        startup_routin()
        start_server()
    except Exception as e:
        try:
            time.sleep(2)
            temp=str(e)
            send_log(temp)
            if temp.isdigit():
                temp=int(temp)
                if temp not in errls: errls.append(temp)
            time.sleep(1)
            print("Error:", str(e))
        except Exception as ee:
            print("Criticall Sytematic Error:")
            print(str(ee)+"\n\n\n#######################################################")


# Error-code definitions (including reserved codes).
# 1: Wi-Fi or socket communication fault.
# 2: Server heartbeat lost (reserved).
# 3: Heater board fault.
# 4: Heater command not accepted.
# 5: STM32 command not accepted.
