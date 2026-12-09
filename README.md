# LandSpy Guard
## Multi-Sensor IoT Landmine-Indication and Remote Surveillance Robot

> **Project status:** Prototype / academic engineering project. The repository contains separate ESP32 firmware sketches for GPS-based location display, ESP32-CAM remote rover control, and pan/tilt camera control. These sketches are not yet demonstrated as one integrated firmware build. AI-based landmine classification is a proposed extension, not a capability established by the current source code.

## 1. Overview

LandSpy Guard is a remotely operated robotic prototype intended to support stand-off inspection of potentially hazardous ground areas. Its documented software components combine a digital detection input and GPS reporting with a camera-equipped rover that can be controlled over a local Wi-Fi access point.

The goal is to let an operator observe the rover remotely, control its movement, and associate a detection signal with GPS coordinates. This prototype is for educational research and must not be used to locate, approach, handle, or verify real explosive devices.

## 2. Repository implementation at a glance

| Firmware file | What the current source implements |
|---|---|
| `Landmine.ino` | ESP32 Wi-Fi web server, digital detection input on GPIO 13, NEO-style serial GPS parsing with TinyGPS++, coordinates/speed/satellite/course display, and a detection-history list |
| `CameraWebServer.ino` | ESP32-CAM camera stream over WebSocket, Wi-Fi soft access point, web-based rover direction controls, PWM speed and light controls |
| `Pan_tilt_servo_motor.ino` | Camera stream and rover controls plus two servo controls for pan and tilt |

These are separate sketches with different pin assignments and network settings. Select and test the appropriate sketch for the actual board and wiring; do not assume all three can be uploaded together or run simultaneously on one board.

## 3. Objectives

- Develop a remotely operated inspection rover prototype.
- Display GPS coordinates and basic GPS telemetry on a local web page.
- Display a digital detection input state and record reported coordinates in a session history.
- Stream camera frames to a browser over a local Wi-Fi network.
- Provide remote movement, speed, illumination, and (in the pan/tilt sketch) camera-angle controls.
- Establish a foundation for future multi-sensor integration and data logging.

## 4. System architecture

### A. GPS and detection-input sketch

```text
Digital detection signal (GPIO 13) ─┐
                                    ├─> ESP32 + application logic
GPS receiver (UART: RX 4, TX 5) ────┘             |
                                                  v
                                      Local Wi-Fi web server
                                                  |
                                                  v
                                  Browser: status + GPS coordinates
                                  + Google Maps link + event history
```

The code reads a digital input on GPIO 13 and parses serial GPS data using TinyGPS++. When the input is HIGH, it adds the current coordinates to the in-memory detection history. GPS values are only meaningful when the receiver reports a valid fix.

### B. Camera rover sketch

```text
Browser controls ── WebSocket (/CarInput) ──> ESP32-CAM
                                                |
Camera sensor ──> frame capture ── WebSocket (/Camera)
                                                |
                                      Motor driver + motors
                                      LED / illumination output
```

The ESP32-CAM hosts a Wi-Fi access point and serves a browser interface. WebSocket messages carry movement, speed, and light commands. Camera frames are sent to the connected browser client.

### C. Pan/tilt extension

The pan/tilt sketch adds two servo outputs controlled by browser sliders. The source assigns GPIO 14 to pan and GPIO 15 to tilt. Verify board pin availability and wiring against the exact ESP32-CAM module before powering the servos.

## 5. Hardware mentioned in project discussions

The following components have been discussed for the broader prototype. Their presence is **not confirmed in every checked-in sketch**.

| Component | Intended role | Evidence / status |
|---|---|---|
| ESP32 / ESP32-CAM | Main controller and camera-enabled rover controller | Present in source |
| GPS receiver (NEO-7M discussed) | Position reporting | GPS UART code present in `Landmine.ino`; exact receiver model must be confirmed |
| Digital metal-detection output / A88 coil discussed | Detection indication | Firmware reads GPIO 13; exact sensor interface and calibration are not documented |
| L298N and DC motors | Rover drive | Motor-control code present; confirm exact driver wiring |
| Pan/tilt servos | Camera positioning | Servo code present in `Pan_tilt_servo_motor.ino` |
| DHT11 | Temperature / humidity | Discussed, not present in checked-in sketches reviewed |
| MQ-5 | Gas sensing | Discussed, not present in checked-in sketches reviewed |
| ESP8266 | Additional connectivity / sensing node | Discussed; integration not established |

Do not infer sensor readings from the project title. Add a sensor to the implemented hardware list only after its wiring, firmware, and test evidence are available.

## 6. Software and libraries

- Arduino IDE / Arduino framework
- ESP32 board support package
- TinyGPS++ (GPS parsing in `Landmine.ino`)
- ESPAsyncWebServer and AsyncTCP (camera rover sketches)
- ESP32 camera driver (`esp_camera.h`)
- ESP32Servo (pan/tilt sketch)
- HTML, CSS, JavaScript and browser WebSocket API

Library versions and the exact ESP32 board profile should be recorded after a successful local build.

## 7. Setup and usage

1. Install Arduino IDE and the ESP32 board package.
2. Install the libraries required by the selected sketch.
3. Open only the sketch matching the hardware configuration.
4. Verify the board model, camera pin map, UART pins, motor-driver pins, servo pins, and power supply.
5. Replace all example Wi-Fi credentials in the source with your own local credentials. Never commit real passwords.
6. Compile and upload to the correct board.
7. Open the Serial Monitor at the baud rate configured by the sketch.
8. Connect a phone or computer to the rover's Wi-Fi access point (for the camera sketches), then open the IP address printed in the Serial Monitor.
9. For the GPS sketch, connect to the configured Wi-Fi network and open the ESP32's assigned IP address.
10. Test each subsystem independently on a safe bench setup before any rover movement.

## 8. Current limitations and engineering notes

- The checked-in sketches are separate examples, not a single integrated multi-sensor application.
- The detection input is a digital GPIO state. The repository does not contain a validated landmine-classification algorithm or AI model.
- The GPS sketch does not check for a valid GPS fix before appending a detection event; stale or default coordinates may therefore be displayed.
- Detection history is stored in RAM and is lost on reset. A continuously HIGH input may append repeated entries on successive loop iterations.
- Temperature/humidity and gas sensing are not implemented in the checked-in sketches reviewed.
- The camera rover uses local Wi-Fi; range and reliability depend on the environment and power supply.
- Motor and servo GPIO assignments must be checked for conflicts with the specific ESP32-CAM board variant.
- The source contains example Wi-Fi credentials. Replace them before use and remove any credentials from public commits.
- No safety certification, explosive-detection validation, field reliability testing, or military qualification is claimed.

## 9. Future work

- Integrate the GPS, detection interface, camera, drive control, and environmental sensors into a documented system architecture.
- Add edge-triggered detection events, GPS-fix validation, timestamps, and persistent event logging.
- Define and validate the metal-sensor signal-conditioning and calibration procedure.
- Add a secure authenticated control interface and configurable network credentials.
- Add a tested data pipeline before describing any feature as AI-enabled.
- Evaluate false positives, repeatability, GPS error, camera latency, communication range, and battery endurance under controlled, safe conditions.
- Add verified circuit diagrams, wiring tables, photographs, and demonstration results.

## 10. Safety

This is an academic prototype only. A metal-sensor indication is not proof of a landmine, and absence of an indication is not proof that an area is safe. Never use this project to approach, excavate, touch, move, or attempt to neutralize suspected explosive devices. Real-world hazards must be handled by qualified explosive-ordnance professionals and relevant authorities.

## 11. Project files

- [Landmine.ino](./Landmine.ino)
- [CameraWebServer.ino](./CameraWebServer.ino)
- [Pan_tilt_servo_motor.ino](./Pan_tilt_servo_motor.ino)

## 12. Author

**Vivek Deshmukh**  
Electronics and Telecommunication Engineering

---

*Documentation reflects the source files currently present in this repository and prior project discussions. Update the implementation status when integrated hardware tests and evidence are available.*
