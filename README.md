# Smart Cane Hardware 🦯

> **Assistive Haptic Navigation System**

A hardware-based assistive device designed for visually impaired users, engineered to provide a reliable electronic "sixth sense" by translating environmental data into physical feedback.

## 🚀 Overview

The Smart Cane leverages advanced proximity sensing to deliver real-time spatial awareness without compromising the user's auditory senses. By prioritizing haptics over audio, the system ensures the user can still actively listen to their surroundings.

### Key Capabilities
- **4-Meter Detection Range**: Utilizing an HC-SR04 Ultrasonic sensor to actively sweep for static obstacles.
- **Dynamic Obstacle Tracking**: Integrating a PIR sensor to detect moving targets (e.g., people crossing the user's path).
- **Phantom Powering**: Efficient GPIO pin management for powering auxiliary sensors without additional power rails.

## 🧠 Haptic Pulse Protocol

Instead of simple buzzes, the system employs a context-aware **Haptic Pulse Protocol** to communicate effectively:

* **🛑 Critical Proximity (< 50cm):** 
  * **Trigger**: Ultrasonic sensor detects an imminent obstacle.
  * **Feedback**: Fast, sharp pulses (`50ms ON / 50ms OFF`) indicating a required immediate stop.
* **⚠️ Dynamic Obstacle (Motion Detected):** 
  * **Trigger**: PIR sensor detects movement in the vicinity.
  * **Feedback**: Slow, warning pulses (`500ms ON / 200ms OFF`) signifying caution for a moving entity.
* **✅ Clear Path:** 
  * **Trigger**: No immediate threats detected.
  * **Feedback**: No feedback, conserving power and preventing sensory overload.

## 🛠️ Hardware Stack

- **Microcontroller**: Arduino Uno / Nano
- **Primary Sensor**: HC-SR04 Ultrasonic (up to 4m range)
- **Secondary Sensor**: PIR Motion Sensor (powered via digital pins 5 & 6)
- **Actuator**: Haptic Vibration Motor / LED Status Indicator

## 👨‍💻 Project Details

- **Author**: Paras Jadhav
- **Institution**: SIT Tumakuru
- **Status**: Engineering Build Complete (Finalized Haptic Navigation System logic)
