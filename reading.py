import serial
import json
from datetime import datetime

ser = serial.Serial('/dev/cu.usbserial-A5069RR4', 115200, timeout=1)


filename = "sensor_data.json"


try:
    with open(filename, 'r') as f:
        stored_data = json.load(f)
except (FileNotFoundError, json.JSONDecodeError):
    stored_data = []

print("Listening for sensor data...\n")

while True:
    try:
        line = ser.readline().decode('utf-8').strip()
        if line:
            data = json.loads(line) 

           
            data['timestamp'] = datetime.now().isoformat()

            
            stored_data.append(data)

            
            with open(filename, 'w') as f:
                json.dump(stored_data, f, indent=4)

            print("Received and stored:", data)

    except json.JSONDecodeError:
        print("Invalid JSON:", line)
    except KeyboardInterrupt:
        print("\nStopping...")
        break
