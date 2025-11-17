# Real-Time People Counter using HOG + SVM (OpenCV C++)

A real-time people detection & counting system built using  
**HOG Descriptor + Linear SVM** and **OpenCV (C++)**.  
The system can count **IN**, **OUT**, and **TOTAL** people in a CCTV video or webcam feed.

---

## 🚀 Features

- Real-time pedestrian detection using OpenCV's default HOG+SVM people detector  
- Tracks people using centroid tracking  
- Counts **IN** and **OUT** movement across a virtual line  
- Supports:
  - Webcam feed
  - Pre-recorded videos
- Lightweight (no GPU required)  
- Fast enough for real-time on CPU  
- Outputs bounding boxes, IDs & movement direction  
- Fully open-source C++ code  

---

## 🧠 System Architecture

1. **Video Input**
2. **Frame Resizing**
3. **HOG + SVM Person Detection**
4. **Centroid Tracking**
5. **Line Crossing Logic**
6. **IN / OUT People Counting**
7. **Visualization (Bounding boxes & Count overlay)**

