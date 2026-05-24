import os
import tempfile

os.environ.setdefault("MPLCONFIGDIR", os.path.join(tempfile.gettempdir(), "a1_matplotlib_cache"))

import matplotlib
matplotlib.use("Agg")

import matplotlib.pyplot as plt
import pandas as pd

RESULTS_FILE = "results.csv"
PLOTS_DIR = "plots"


def plot_metric(data, dataset, metric, ylabel, filename):
    current = data[data["dataset"] == dataset]

    plt.figure(figsize=(11, 6))
    for algorithm in current["algorithm"].unique():
        alg_data = current[current["algorithm"] == algorithm]
        plt.plot(
            alg_data["size"],
            alg_data[metric],
            marker="o",
            markersize=3,
            linewidth=1.8,
            label=algorithm,
        )

    plt.title(f"{dataset}: {ylabel}")
    plt.xlabel("Array size")
    plt.ylabel(ylabel)
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(PLOTS_DIR, filename), dpi=300)
    plt.close()


def main():
    os.makedirs(PLOTS_DIR, exist_ok=True)
    data = pd.read_csv(RESULTS_FILE)

    for dataset in data["dataset"].unique():
        plot_metric(
            data,
            dataset,
            "time_microseconds",
            "Time, microseconds",
            f"{dataset}_time.png",
        )
        plot_metric(
            data,
            dataset,
            "char_comparisons",
            "Character comparisons",
            f"{dataset}_comparisons.png",
        )

    print(f"Plots saved to {PLOTS_DIR}")


if __name__ == "__main__":
    main()
