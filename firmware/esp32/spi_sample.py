from machine import Pin, SPI
import time


# SPI hardware configuration.

# HSPI configuration (SPI mode 0, 10 kHz).

# SCK  = GPIO 14
# MOSI = GPIO 13
# MISO = GPIO 12
# CS   = GPIO 15


spi = SPI(1, baudrate=10000, polarity=0, phase=0,
          sck=Pin(14), mosi=Pin(13), miso=Pin(12))

# Software-controlled chip select on GPIO 15.
cs = Pin(15, Pin.OUT)
cs.value(1)  # Idle state: chip select high.

counter = 0

print("Starting SPI Master on Pins 12-15...")
print("If wiring is correct, your STM32 LED on PB0 should toggle.")

while True:
    try:
        # Prepare a one-byte test payload.
        data_to_send = bytes([counter])

        # Assert chip select.
        cs.value(0)

        # Transmit the payload.
        spi.write(data_to_send)

        # Deassert chip select.
        cs.value(1)

        print(f"Sent: {counter} (Hex: {hex(counter)})")

        # Set the payload for subsequent transfers to 1.
        counter = 1

        # Wait 500 ms between transfers.

        time.sleep(0.5)

    except Exception as e:
        print(f"Error: {e}")
        time.sleep(1)
