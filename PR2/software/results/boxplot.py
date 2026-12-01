import pandas as pd
import seaborn as sns
import os
import matplotlib
import matplotlib.pyplot as plt

matplotlib.use("Agg")

ORDER = [
    "RANDOM",
    "GREEDY",
    "LOCALSEARCH",
    "AGG-UN",
    "AGG-SF",
    "AGE-UN",
    "AGE-SF",
    "AM-ALL",
    "AM-RAND",
    "AM-BEST"
]

def main():
    
    fnames = [f for f in os.listdir(".") if f.endswith(".csv")]

    if not fnames:
        print("No hay archivos CSV en esta carpeta.")
        return
    
    print(f"CSV detectados: {len(fnames)}")
    for fname in fnames:
        print(f"\nProcesando {fname}...")
        df = pd.read_csv(fname)
        required_columns = ["alg", "fitness"]
        valid = True
        for col in required_columns:
            if col not in df.columns:
                print(f"ERROR: falta columna '{col}'")
                valid = False
        if not valid:
            continue
        df["alg"] = df["alg"].str.upper()
        plt.figure(figsize=(12, 6))
        sns.boxplot(
            data=df,
            x="alg",
            y="fitness",
            order=ORDER
        )
        plt.xlabel("Algoritmo")
        plt.ylabel("Fitness")
        plt.xticks(rotation=20)
        plt.tight_layout()
        output = fname.replace(".csv", ".png")
        plt.savefig(output)
        plt.close()
        print(f"OK -> {output}")
    print("\nTerminado.")

if __name__ == "__main__":
    main()