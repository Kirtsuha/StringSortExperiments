
import pandas as pd
import matplotlib.pyplot as plt

# =========================
# Загрузка данных
# =========================

df = pd.read_csv("results/results.csv")

# =========================
# Настройки matplotlib
# =========================

plt.rcParams["font.family"] = "DejaVu Sans"
plt.rcParams["figure.figsize"] = (12, 7)

# =========================
# Получаем уникальные значения
# =========================

algorithms = sorted(df["algo"].unique())
types = sorted(df["type"].unique())

# =========================
# ГРАФИКИ ВРЕМЕНИ
# =========================

for test_type in types:
    subset = df[df["type"] == test_type]

    plt.figure()

    for algo in algorithms:
        algo_data = subset[subset["algo"] == algo]

        algo_data = algo_data.sort_values("n")

        plt.plot(
            algo_data["n"],
            algo_data["time_ms"],
            marker='o',
            label=algo
        )

    plt.xlabel("Array size (n)")
    plt.ylabel("Time (ms)")
    plt.title(f"Execution time — {test_type} arrays")

    plt.grid(True)
    plt.legend()

    plt.tight_layout()

    plt.savefig(f"results/time_{test_type}.png")
    plt.close()

# =========================
# ГРАФИКИ СРАВНЕНИЙ
# =========================

for test_type in types:
    subset = df[df["type"] == test_type]

    plt.figure()

    for algo in algorithms:
        algo_data = subset[subset["algo"] == algo]

        algo_data = algo_data.sort_values("n")

        plt.plot(
            algo_data["n"],
            algo_data["comparisons"],
            marker='o',
            label=algo
        )

    plt.xlabel("Array size (n)")
    plt.ylabel("Character comparisons")
    plt.title(f"Character comparisons — {test_type} arrays")

    plt.grid(True)
    plt.legend()

    plt.tight_layout()

    plt.savefig(f"results/comparisons_{test_type}.png")
    plt.close()

print("All graphs generated successfully.")