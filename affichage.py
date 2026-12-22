###
FILE *f=fopen("donnees.txt","w");
        fprintf(f, "%d %s\n", n_tranche, "nb de niveaux E_i");
        for(int i=0;i<n_tranche;i++){
            fprintf(f, "%e %d\n", E_i[i], N_i[i]);
        }
        fprintf(f, "%e %s\n", E_max, "Emax");
        fprintf(f, "%e %s\n", U, "<U>sys");

###
import matplotlib.pyplot as plt
import numpy as np
import os
import csv
import matplotlib.ticker as ticker

def getab(fichier): #Récupère les données de l'échantillon
  x=[]
  y=[]
  chemin_complet = os.path.expanduser(fichier)
  with open(chemin_complet,'rt', newline='') as f:
    data = csv.reader(f)
    first_row = next(data, None)
    n_tranche=int(first_row[0])
    for i in range(n_tranche-2):
      row_i=next(data, None)
      x.append(float(row_i[0]))
      y.append(float(row_i[1]))
  return (x, y)

x, y=getab('~/Documents/prog/C/Maxwell-Boltzmann/donnees200000.txt')

max=0
for i in range(len(x)-1):
  if y[i]!=0 and y[i+1]==0:
    max=i+1

max=(len(x)-max)//3
ax = plt.gca()
ax.yaxis.set_major_locator(ticker.MultipleLocator(1))
ax.xaxis.set_major_locator(ticker.MultipleLocator(1e-20))
plt.xlim(0, x[max])

#plt.grid(True)
plt.plot(x, y, 'bo')
#plt.legend(loc = 'best')
plt.show()
