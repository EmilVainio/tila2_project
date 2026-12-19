import matplotlib.pyplot as plt
import numpy as np
import matplotlib.animation as animation

file = open("orbit_coords.xyz")

# p = [[[],[]],   [[],[]],    [[],[]]]
# x1 = []
# y1 = []
# x2 = []
# y2 = []
# x3 =[]
# y3 = []

x = []
y = []
n = 0
for i in file:
    line = i.split(' ')
    if line[0] == '0':
        x.append(np.float64(line[1]))
        y.append(np.float64(line[2]))
print(max(x), min(x), max(y), min(y))
    
    # for j in range(len(i.split('/')-1)):
        # p[j].append(np.float64(i.split("/")[i].split("\t")[0]))
        # p[j].append(np.float64(i.split("/")[i].split("\t")[1]))
    
#     x1.append(np.float64(i.split("/")[0].split("\t")[0]))
#     y1.append(np.float64(i.split("/")[0].split("\t")[1]))
#     x2.append(np.float64(i.split("/")[1].split("\t")[0]))
#     y2.append(np.float64(i.split("/")[1].split("\t")[1]))
#     x3.append(np.float64(i.split("/")[2].split("\t")[0]))
#     y3.append(np.float64(i.split("/")[2].split("\t")[1]))
    

# fig, ax = plt.subplots()


# aur = ax.plot(x1[0], y1[0], c='y', linewidth=3.0)[0]
# jupi = ax.plot(x2[0], y2[0])[0]
# maa = ax.plot(x3[0], y3[0])[0]

# ax.set(xlim=(-9*10**8, 9*10**8), ylim=(-9*10**8, 9*10**8))
# def update(frame):

#     x = x1[:frame]
#     y = y2[:frame]

#     jupi.set_xdata(x2[:frame])
#     jupi.set_ydata(y2[:frame])

#     aur.set_xdata(x1[:frame])
#     aur.set_ydata(y1[:frame])

#     maa.set_xdata(x3[:frame])
#     maa.set_ydata(y3[:frame])

#     return (jupi, aur, maa)

# ani = animation.FuncAnimation(fig=fig, func=update, frames=len(x1), interval=20)


# plt.show()