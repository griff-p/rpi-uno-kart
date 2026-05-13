# rpi-uno-kart
![Kart Image](Media/pictures/prototype.jpg)
## Overview

This project explores design and development of a small scale autonomous vehicle using:
* Raspberry Pi
* Arduino 
* Sensor suite (ultrasonic, IMU, camera)
* ROS2

Designed around a split architecture:
* Raspberry Pi handles high-level processing and ROS2 integration
* Arduino handles low-level sensor interfacing 

## Development Goals:

* Learning platform for robotics and autonomous systems
* Foundation to experiment with:
    * Embedded Systems
    * ROS2
    * Perception
    * Localization
    * Planning and Control algorithms

## Current Progress

* Initial prototype is assembled and wired 
* Tested sensor data pipeline (all sensor data streamed from arduino to pi over serial in CSV format)
* ROS2 node created to publish full serial stream (just for testing)
* Ultrasonic ROS2 node implemented:
    * Parses Serial Data
    * Publishes front/left/right distance topics

## In Progress

* Modify ultrasonic topics to sesnor_msgs/Range
* Expand parsing/publishing pipeline:
    * IMU (sensor_msgs/IMU)
    * Wheel Encoders (sensor_msgs/JointState)
* Mount and Secure:
    * Pi
    * Arduino
    * Motor Driver
    * Batteries
    * Camera

## Future Plans
* Improved Chassis Design
* Motor Control
* Sensor Fusion
* Camera based perception

## Stack
* Pi running ubuntu 22.04 with ROS2 Humble
* C++
* Arduino IDE (potential migration to PlatformIO with VS code extension)