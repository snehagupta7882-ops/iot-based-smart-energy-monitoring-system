import pandas as pd
import matplotlib.pyplot as plt

# Read CSV file
data = pd.read_csv("energy_data.csv")

# Plot graph
plt.figure(figsize=(8,5))
plt.plot(data["Time"], data["EnergyValue"], marker="o")

# Threshold lines
plt.axhline(y=1300, linestyle="--", label="Low/Normal")
plt.axhline(y=2800, linestyle="--", label="High Alert")

plt.title("ESP32 Smart Energy Monitoring System")
plt.xlabel("Time")
plt.ylabel("Energy Value")
plt.grid(True)
plt.legend()

plt.show()