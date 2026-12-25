"""Draws a saved drive: python3 scripts/plot_drive.py drive.csv (needs matplotlib and numpy)"""

import sys

import matplotlib.pyplot as plt
import numpy as np

drive = np.genfromtxt(sys.argv[1], delimiter=",", names=True)
distance = np.hypot(drive["person_x"] - drive["robot_x"], drive["person_y"] - drive["robot_y"])
print(f"Average distance to the person: {distance.mean():.2f} m, largest: {distance.max():.2f} m")

figure, (room, graph) = plt.subplots(1, 2, figsize=(12, 4.8))
room.plot([-5, 5, 5, -5, -5], [-4, -4, 4, 4, -4], color="black", linewidth=3)
room.plot(drive["person_x"], drive["person_y"], color="#ff7f0e", label="person")
room.plot(drive["robot_x"], drive["robot_y"], color="#1f77b4", label="robot")
room.plot(drive["robot_x"][0], drive["robot_y"][0], "^", color="#1f77b4", label="robot start")
room.set_title("The room from above, in metres")
room.axis("equal")
room.legend(loc="upper center", bbox_to_anchor=(0.5, -0.07), ncol=3)

graph.plot(drive["time"], distance, color="#1f77b4")
graph.axhline(1.0, color="black", linestyle="--", linewidth=1, label="wanted")
graph.set_ylim(0, 3)
graph.set_xlabel("time in s")
graph.set_ylabel("distance in m")
graph.set_title("Distance between robot and person")
graph.legend()
figure.tight_layout()
figure.savefig("docs/drive.png", dpi=110)
print("Saved docs/drive.png")
