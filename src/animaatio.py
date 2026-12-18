import matplotlib.pyplot as plt
import numpy as np
import matplotlib.animation as animation

file = open("miau.txt")

p = []
x1 = []
y1 = []
x2 = []
y2 = []
for i in file:
    p.append(i.split("\n")[0].split("\t"))
    
    x1.append(np.float64(i.split("\n")[0].split("\t")[0]))
    y1.append(np.float64(i.split("\n")[0].split("\t")[1]))
    x2.append(np.float64(i.split("\n")[0].split("\t")[2]))
    y2.append(np.float64(i.split("\n")[0].split("\t")[3]))
    

fig, ax = plt.subplots()


aur = ax.plot(x1[0], y1[0], c='y', linewidth=7.0)[0]
jupi = ax.plot(x2[0], y2[0])[0]

ax.set(xlim=(-9*10**8, 9*10**8), ylim=(-9*10**8, 9*10**8))
def update(frame):

    x = x1[:frame]
    y = y2[:frame]

    jupi.set_xdata(x2[:frame])
    jupi.set_ydata(y2[:frame])

    aur.set_xdata(x1[:frame])
    aur.set_ydata(y1[:frame])

    return (jupi, aur)

ani = animation.FuncAnimation(fig=fig, func=update, frames=800, interval=10)


plt.show()