import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import curve_fit

# Dati
x_data = np.array([11, 48, 256, 2332, 28742, 414641, 7532393])
y_data = np.array([1, 1, 3, 5, 42, 600, 12958])


# Funzione polinomiale di secondo grado
def quadratic(x, a, b, c):
    return a * x**2 + b * x + c

# Adattamento quadratico
popt_quadratic, _ = curve_fit(quadratic, x_data, y_data)

a, b, c = popt_quadratic

# Plot dei dati
plt.scatter(x_data, y_data, label='Dati', color='red')


# Plot della funzione quadratica adattata
plt.plot(x_data, quadratic(x_data, *popt_quadratic), label='Quadratica', color='green')


# Etichette e titolo
plt.xlabel('Numero di Primi Generati')
plt.ylabel('Tempo di Esecuzione (secondi)')
equation = f"Adattamento Quadratico: y = {a:.2e}x^2 + {b:.2e}x + {c:.2e}"
plt.title(equation)
plt.legend()
plt.xscale('log')  # Usa scala logaritmica per l'asse x per migliorare la leggibilità
plt.yscale('log')  # Usa scala logaritmica per l'asse y per migliorare la leggibilità
plt.grid(True)

# Visualizzazione del grafico
plt.show()

# Stampare i parametri delle funzioni adattate
print("Parametri funzione quadratica:", popt_quadratic)