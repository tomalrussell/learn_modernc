import numpy as np
import matplotlib.pyplot as plt

import logistic

logistic.logistic_series(1,1,1)

def plot_logistic_map(r_min, r_max, filename, steps=5000):
    last_n_values = 100
    logistic_result = []
    r_input = []
    for r in np.linspace(r_min, r_max, steps):
        r_input.append([r] * last_n_values)
        logistic_result.append(logistic.logistic_series(r, 0.1, 1000)[-last_n_values:])

    f, ax = plt.subplots(figsize=(13, 6))
    ax.scatter(r_input, logistic_result, s=0.001)
    ax.set_xlabel(r"$r$")
    ax.set_ylabel(r"$\mathrm{logistic}(r, x)$")
    f.savefig(filename)
    plt.close(f)

    

if __name__ == "__main__":

    plot_logistic_map(2, 8, "plot.png")
