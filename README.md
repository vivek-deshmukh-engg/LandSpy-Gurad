# LandSpy Guard — Remote Inspection Rover Prototype

LandSpy Guard is an academic ESP32 / ESP32-CAM rover prototype with separate sketches for a digital sensor-input/GPS status page, camera streaming with rover controls, and camera pan/tilt control.

> **Implementation status:** The repository contains three separate Arduino sketches. The GPS/status sketch logs rising-edge sensor-input events only when a recent GPS fix is available. The camera sketches provide local Wi-Fi camera streaming and browser-based rover controls. The sketches are not one integrated firmware build. No AI landmine classifier, explosive-detection validation, field trial or safety certification is present.

## 1. Project objectives

- Provide a remotely operated camera rover for educational stand-off observation.
- Display a digital sensor input state and GPS telemetry on a local web page.
- Associate a rising-edge sensor-input event with a recent GPS position when available.
- Stream ESP32-CAM images to a browser over WebSocket.
- Provide basic motor, speed and illumination controls.
- Add pan/tilt camera positioning in the separate servo sketch.

**Safety boundary:** A digital sensor input or metal-sensor indication is not proof of a landmine, and absence of an indication is not proof that an area is safe. Never use this academic prototype to approach, touch, excavate, move or attempt to neutralize suspected explosive devices. Real-world hazards must be handled by qualified professionals and relevant authorities.

## 2. Source files

| Sketch | Functionality | Main libraries |
|---|---|---|
| [Landmine.ino](./Landmine.ino) | GPIO13 sensor input, GPS parsing, recent-fix validation, rising-edge event history, HTTP status page | ESP32 Wi-Fi/WebServer, TinyGPS++ |
| [CameraWebServer.ino](./CameraWebServer.ino) | ESP32-CAM stream, local access point, browser motor/speed/light controls | ESP32 camera, AsyncTCP, ESPAsyncWebServer |
| [Pan_tilt_servo_motor.ino](./Pan_tilt_servo_motor.ino) | Camera rover controls plus pan/tilt servos | Above libraries plus ESP32Servo |

These sketches have different board assumptions and pin assignments. Open and upload only one sketch at a time to the board matching its wiring. Do not combine them into a single firmware image without a deliberate integration and pin-conflict review.

## 3. Current GPS and sensor-input behavior

The GPS sketch uses:
- Detection input: GPIO13.
- GPS UART RX: GPIO4.
- GPS UART TX: GPIO5.
- GPS baud rate: 9600.
- Recent GPS fix requirement: location valid and younger than 5 seconds.

A new event is recorded only on the inactive-to-active transition of the digital input. If the input activates without a recent GPS fix, the firmware prints a message and does not create a location record. The event history is held in RAM and retains at most the 10 most recent entries.

The firmware labels this signal as a **sensor input event**. It does not infer or certify the presence of a mine or explosive device.

## 4. Camera rover architecture

```text
Browser controls
   | WebSocket /CarInput
   v
ESP32-CAM ----> Motor driver ----> DC motors
   |
   +---- Camera capture
           | WebSocket /Camera
           v
        Browser image view
```

The camera sketches create a local Wi-Fi access point. The browser connects to the ESP32-CAM host and exchanges control messages and JPEG frames. The pan/tilt sketch adds servo commands through the same control WebSocket.

## 5. Wi-Fi credential setup

Before uploading any sketch, replace these example values locally:
- `WIFI_SSID` / `WIFI_PASSWORD` in `Landmine.ino`.
- `AP_SSID` / `AP_PASSWORD` in the camera sketches (currently named `ssid` and `password`).

Do not commit real credentials. Earlier repository revisions contained hard-coded Wi-Fi values. If any of those values were real or reused elsewhere, change them; removing them from the latest files does not erase them from Git history.

## 6. Build and upload

### Landmine.ino

1. Install Arduino IDE and the ESP32 board package.
2. Install TinyGPS++.
3. Open `Landmine.ino`.
4. Select the correct ESP32 board and serial port.
5. Confirm GPIO13 sensor output wiring and GPS UART wiring.
6. Set Wi-Fi credentials locally, compile and upload.
7. Open Serial Monitor at 115200 baud and use the printed IP address.

### CameraWebServer.ino

1. Use a supported ESP32-CAM board profile matching the camera pin map in the sketch.
2. Install ESPAsyncWebServer and its AsyncTCP dependency compatible with your ESP32 core version.
3. Configure local access-point credentials.
4. Verify the motor driver, motor supply, common ground and all GPIO assignments before powering motors.
5. Compile and upload; connect to the access point and open the printed AP IP address.

### Pan_tilt_servo_motor.ino

Follow the camera setup above and additionally install ESP32Servo. Confirm that the selected ESP32-CAM board exposes the configured servo pins and that servo power is supplied separately with a suitable common ground.

Library versions and board revisions must be recorded after a successful build. This repository does not currently claim that all three sketches compile against one common ESP32 core/library version.

## 7. Known limitations

- The three sketches are separate examples, not a unified multi-sensor application.
- No AI model or validated landmine-detection algorithm is included.
- The GPS sketch stores events in RAM; history is lost on reset.
- GPS location is unavailable until the receiver obtains a valid recent fix.
- The digital sensor input requires an electrically compatible output and a defined idle state; verify the exact sensor interface before connecting it.
- Camera rover range and reliability depend on Wi-Fi conditions, power quality and antenna placement.
- Motor/servo pin assignments, PWM channels and camera pin maps are board-specific and must be checked against the exact module.
- The camera web interface is a local prototype and does not implement production authentication or encrypted transport.
- No explosive-detection accuracy, operational field performance or safety certification is claimed.

## 8. Next engineering work

1. Confirm exact ESP32-CAM board revision, motor driver, motors, sensor interface and GPS breakout.
2. Create a single verified wiring diagram for each sketch separately.
3. Compile each sketch with pinned board-core and library versions.
4. Test GPS fix loss, switch bounce, event history limit and Wi-Fi loss on a bench.
5. Add authenticated control and a command timeout that stops motors if the control link is lost.
6. Integrate sensors only after each module has independent test evidence.
7. Keep any AI research separate until there is a defined, safe dataset and reproducible evaluation protocol.

## Author

**Vivek Deshmukh** · Electronics and Telecommunication Engineering
