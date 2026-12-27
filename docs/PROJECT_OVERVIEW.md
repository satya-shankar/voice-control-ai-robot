# Project Overview

## Goal
An educational mobile robot that accepts spoken direction commands through a Python speech interface and Bluetooth serial link.

## Implemented in this repository
- Continuous Python speech capture and fixed command mapping.
- HC-05 serial command transport.
- Arduino motor-control firmware for an L298N driver.
- HC-SR04 front obstacle check before forward movement.
- Optional two-IR-sensor line-follow mode.
- Stop command and stop-on-exit behaviour in Python.

## Not included in this release
DHT11, MPU6050, camera vision, GPS, wheel encoders, cloud dashboard and offline speech recognition. These are future extensions, not completed features.

## Software flow
1. Microphone captures speech.
2. Speech recognition converts speech to text.
3. Python maps text to a one-character command.
4. HC-05 sends the command to Arduino.
5. Arduino checks sensor conditions and drives the L298N outputs.

## Limitations
The ultrasonic sensor only monitors the forward direction. IR line following needs calibration for the surface and sensor module. No closed-loop speed or distance control is provided.
