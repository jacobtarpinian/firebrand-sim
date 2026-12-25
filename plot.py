import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("ember.csv")
for n, path in df.groupby("ember"):
    plt.plot(path.x, path.z)

plt.xlabel("x (m)")
plt.ylabel("z (m)")
plt.show()
