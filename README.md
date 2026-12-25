# Person-following robot

A small ROS 2 project in C++. A robot looks around with a LiDAR, finds a person and follows them, staying about a metre behind. It runs in a simple simulator, so you don't need a real robot.

![The robot follows a person through a room](docs/drive.gif)

One drive in the simulator, four times faster than real time.

## How it works

Three nodes talk to each other over topics:

```
simulator  --/scan-->  tracker  --/person_position-->  follower  --/cmd_vel-->  simulator
```

**tracker** turns the scan into points and groups points that are close together. A group between 10 and 70 cm wide could be a person. It starts with the closest one, and after that always picks the group nearest to where the person was in the last scan. That way it doesn't switch to someone else who walks past.

**follower** turns towards the person and drives faster the further away they are. If the person disappears for half a second it stops driving and turns to the side where they were last seen. After 8 seconds it gives up and waits.

**simulator** replaces the robot: an empty room, one person walking in a loop, and a LiDAR with 360 beams and a little noise.

`talker`, `battery` and `scan_reader` are the first ROS 2 nodes in this repo. `scan_reader` is a good one to read first, since it only prints the closest distance in a scan.

## Run it

You need [pixi](https://pixi.sh), which installs ROS 2 Jazzy into this folder. `pixi.toml` is set up for Macs with Apple Silicon.

```
pixi shell
colcon build
source install/setup.zsh
ros2 launch person_tracker demo.launch.py
```

Use `setup.bash` if your shell is bash. Every two seconds you should see the distance to the person. Stop it with Ctrl+C.

To make the clip above from your own run (needs `matplotlib`, `numpy` and `pillow`):

```
ros2 launch person_tracker demo.launch.py log_file:=drive.csv
python3 scripts/animate_drive.py drive.csv
python3 scripts/plot_drive.py drive.csv
```

The second script draws the plot below.

Tests: `colcon test && colcon test-result --verbose`

## Why is the distance 1.7 m and not 1 m?

![The path and the distance over time](docs/drive.png)

The follower only uses proportional control. To drive at the person's walking speed of 0.5 m/s it needs an error of 0.5 m, so it always lags behind. The remaining 0.17 m is there because the LiDAR sees the front of the person, not the middle. An integral part would remove the lag.

## What it can't do yet

- It doesn't avoid obstacles. The simulated room is empty for that reason.
- Anything as wide as a person counts as a person, also a chair.
- Gazebo and a camera are not connected yet.
