import serial
import pyautogui

# Set the serial port to ttyUSB1 which is where the FTDI is connected
ser = serial.Serial('/dev/ttyUSB0', 9600)

while True:
    line = ser.readline().decode('utf-8').strip()  # Read lines from serial port
    print(line)
    if line:
        pyautogui.write(line)  # Simulate typing the received text

