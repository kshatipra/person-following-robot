"""Turns a saved drive into a GIF: python3 scripts/animate_drive.py drive.csv

Needs matplotlib, numpy and pillow. The GIF runs four times faster than the drive.
"""

import sys

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation, PillowWriter

STEP = 4  # use every 4th row, which is 0.4 seconds of the drive

drive = np.genfromtxt(sys.argv[1], delimiter=",", names=True)[::STEP]

figure, axis = plt.subplots(figsize=(6, 5))
axis.plot([-5, 5, 5, -5, -5], [-4, -4, 4, 4, -4], color="black", linewidth=3)
axis.set_aspect("equal")
axis.axis("off")
person_trail, = axis.plot([], [], color="#ff7f0e", alpha=0.35)
robot_trail, = axis.plot([], [], color="#1f77b4", alpha=0.35)
gap, = axis.plot([], [], color="grey", linestyle=":", linewidth=1)
person, = axis.plot([], [], "o", color="#ff7f0e", markersize=16, label="person")
robot, = axis.plot([], [], "o", color="#1f77b4", markersize=16, label="robot")
heading, = axis.plot([], [], color="white", linewidth=3)  # shows where the robot is looking
axis.legend(loc="upper center", bbox_to_anchor=(0.5, 0.02), ncol=2, frameon=False)
title = axis.set_title(" ")
figure.tight_layout()


def draw(frame):
    row = drive[frame]
    past = drive[:frame + 1]
    person_trail.set_data(past["person_x"], past["person_y"])
    robot_trail.set_data(past["robot_x"], past["robot_y"])
    gap.set_data([row["robot_x"], row["person_x"]], [row["robot_y"], row["person_y"]])
    person.set_data([row["person_x"]], [row["person_y"]])
    robot.set_data([row["robot_x"]], [row["robot_y"]])
    heading.set_data([row["robot_x"], row["robot_x"] + 0.25 * np.cos(row["robot_angle"])],
                     [row["robot_y"], row["robot_y"] + 0.25 * np.sin(row["robot_angle"])])
    distance = np.hypot(row["person_x"] - row["robot_x"], row["person_y"] - row["robot_y"])
    title.set_text(f"{row['time']:.0f} s, distance {distance:.1f} m")


FuncAnimation(figure, draw, frames=len(drive)).save("docs/drive.gif", writer=PillowWriter(fps=10), dpi=80)
print("Saved docs/drive.gif")
