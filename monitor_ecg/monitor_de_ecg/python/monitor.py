import time
import serial
import matplotlib.pyplot as plt
import matplotlib.animation as animation

def animate(i, ser, time_list, ecg_list):

    current_time = time.time()-start_time

    time_list.append(current_time)
    time_list_1 = time_list[-1500:]
    time_list_2 = time_list[-100:]
    
    data_file.write(str(current_time) + ' ')

    data_string = ser.readline().decode('ascii')

    try:
        data_float = float(data_string)
        ecg_list.append(data_float)
        data_file.write(data_string + '\n')
    except:                                                             
        pass

    ecg_list_1 = ecg_list[-1500:]
    ecg_list_2 = ecg_list[-100:]

    complete.clear()
    complete.plot(time_list_1, ecg_list_1, color = 'r', linewidth = 1)
    complete.set_ylim([0, 1024])
    complete.set_title('ECG (Completo)', fontsize = 8, fontweight = 'bold', fontstyle = 'italic')
    complete.grid(linestyle = '--')

    zoom.clear()
    zoom.plot(time_list_2, ecg_list_2, color = 'r', linewidth = 1)
    zoom.set_ylim([0, 1024])
    zoom.set_title('ECG (Ampliado)', fontsize = 8, fontweight = 'bold', fontstyle = 'italic')
    zoom.grid(linestyle = '--')

file_path = 'C:/Users/vicos/Desktop/'
data_file = open(file_path + 'ecg' + '.txt', 'w')
data_file.write('Tempo' + ' ' + 'ECG' + '\n')

start_time = time.time()
time_list = []
ecg_list = []

window, (complete, zoom) = plt.subplots(2, figsize = [8, 6])
window.suptitle('Monitor de ECG', fontsize = 20, fontweight = 'bold')
window.supxlabel('Tempo (s)', fontsize = 14, fontweight = 'bold')
window.set_facecolor("#ffcaaf")

ser = serial.Serial('COM9', 115200)
time.sleep(2)

ani = animation.FuncAnimation(window, animate, frames = 100, fargs = (ser, time_list, ecg_list), interval = 1)
plt.show()

ser.close()
data_file.close()