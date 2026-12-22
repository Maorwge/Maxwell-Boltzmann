import matplotlib.pyplot as plt
import numpy


#x=np.array([2.3, 2.4, 2.45,2.5, 2.55 ,2.6, 2.65,2.7])
#y=np.array([1.24, 2.45, 3.41,4.45, 5.93 ,7.60, 9.87,12.40])
#---
x=np.array([0.5,1.0, 1.5 ,3.5, 4.0, 4.5, 5.0, 5.5, 6.0])
y=np.array([5.34, 5.64, 5.80,6.12, 6.25, 6.33, 6.52, 6.61, 6.73])



p=np.polyfit(x, y, 1) #Return highest to lowest power
a, b = p
print(a, b) #Il faudra peut-être diviser b par a ou qqchose comme ça


plt.plot(x, y, 'b+')
plt.show()

