import csv
import os
from collections import defaultdict

import matplotlib.pyplot as plt


def read_results(filename):
    rows = []
    with open(filename, "r", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        for row in reader:
            rows.append(row)
    return rows


def plot_metric(rows, metric, ylabel, output_dir):
    datasets = sorted(set(row["dataset"] for row in rows))

    for dataset in datasets:
        algorithms = defaultdict(list)

        for row in rows:
            if row["dataset"] == dataset:
                size = int(row["size"])
                value = float(row[metric])
                algorithms[row["algorithm"]].append((size, value))

        plt.figure(figsize=(12, 7))

        for algorithm, values in sorted(algorithms.items()):
            values.sort()
            sizes = [item[0] for item in values]
            measurements = [item[1] for item in values]
            plt.plot(sizes, measurements, marker="o", label=algorithm)

        plt.title(f"{dataset}: {ylabel}")
        plt.xlabel("Array size")
        plt.ylabel(ylabel)
        plt.grid(True)
        plt.legend()
        plt.tight_layout()

        output_path = os.path.join(output_dir, f"{dataset}_{metric}.png")
        plt.savefig(output_path, dpi=150)
        plt.close()


def main():
    csv_file = "a1_results.csv"
    output_dir = "a1_plots"

    if not os.path.exists(csv_file):
        print("File a1_results.csv was not found")
        return

    os.makedirs(output_dir, exist_ok=True)

    rows = read_results(csv_file)
    plot_metric(rows, "avg_time_us", "Average time, microseconds", output_dir)
    plot_metric(rows, "avg_char_comparisons", "Average character comparisons", output_dir)


if __name__ == "__main__":
    main()
