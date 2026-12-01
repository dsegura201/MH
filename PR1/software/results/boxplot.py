import pandas as pd
import seaborn as sns
import os
import matplotlib
import matplotlib.pyplot as plt

matplotlib.use("Agg")

def main():
    fnames:list[str] = [f for f in os.listdir(".") if ".csv" in f]
    if not fnames:
        print("No hay CSV en esta carpeta.")
        return

    print(f"CSV detectados: {len(fnames)}")
    for fname in fnames:
        print(f"Procesando {fname}...")
        df = pd.read_csv(fname)
        if "alg" not in df.columns or "fitness" not in df.columns:
            print(f"  Saltado: faltan columnas alg/fitness en {fname}")
            continue
        df['alg'] = df['alg'].str.upper()
        p = sns.catplot(data=df, x="alg", y="fitness", aspect=1, kind="box")
        p.set(xlabel="Algoritmo", ylabel="Fitness")
        foutput = fname.replace(".csv", ".png")
        p.savefig(foutput)
        plt.close(p.fig)
        print(f"  OK -> {foutput}")

    print("Terminado.")
        
if __name__ == '__main__':
    main()
