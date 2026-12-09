import serial
import time
import matplotlib.pyplot as plt
ser = serial.Serial('/dev/cu.usbmodem11201', 9600, timeout=1)
times = []
y = []
while(len(y) < 200):
    number = ser.readline().decode('utf-8').strip()
    TIME = time.perf_counter()
    try:
        number = int(number)
        y.append(number)
        times.append(TIME)
    except ValueError:
        continue
x = [t - times[0] for t in times]
ser.close()
plt.plot(x, y)
plt.xlabel("Time (seconds)")
plt.ylabel("Counter value")
plt.title("Trial firmware Plot")
plt.show()
difference = [for ) in ]


