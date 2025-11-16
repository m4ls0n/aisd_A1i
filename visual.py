import csv
import matplotlib.pyplot as plt

S_exact = 0.9445

Ns_wide, S_wide, err_wide = [], [], []
Ns_narrow, S_narrow, err_narrow = [], [], []

with open("data.csv", newline="") as f:
    reader = csv.DictReader(f)
    for row in reader:
        n = int(row["n"])
        rect = row["rect"]
        est = float(row["estimate"])
        abs_err = float(row["abs_err"])
        rel_err = float(row["rel_err"])
        if rect == "wide":
            Ns_wide.append(n)
            S_wide.append(est)
            err_wide.append(rel_err)
        else:
            Ns_narrow.append(n)
            S_narrow.append(est)
            err_narrow.append(rel_err)

#график оценки площади
plt.figure()
plt.axhline(S_exact, color="black", linestyle="--", label="exact")
plt.plot(Ns_wide, S_wide, label="wide")
plt.plot(Ns_narrow, S_narrow, label="narrow")
plt.xlabel("n")
plt.ylabel("estimated area")
plt.legend()
plt.grid(True)
plt.savefig("areaVSn.png", dpi=200)

#график относительной ошибки
plt.figure()
plt.plot(Ns_wide, err_wide, label="wide")
plt.plot(Ns_narrow, err_narrow, label="narrow")
plt.xlabel("n")
plt.ylabel("relative error")
plt.yscale("log")
plt.legend()
plt.grid(True, which="both")
plt.savefig("rel_errVSn.png", dpi=200)