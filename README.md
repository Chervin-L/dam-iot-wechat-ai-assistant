# IoT-Based Dam Environmental Monitoring and Temperature Control System with an AI Voice Assistant
[简体中文](./README_ch.md) · [Chinese design report](./作品介绍文档_物联网信息采集与ai助手.docx) · [Editable architecture diagram](./系统架构图/System%20Architecture.svg)

As mass concrete cures, its core and surface can cool at different rates. Operators need to compare temperatures across locations and check whether cooling water is flowing. This prototype uses separate STM32 projects for **six-channel monitoring** and **three-probe valve control**. An ESP32-S3 voice terminal answers water engineering questions.

## Hardware and architecture

| Prototype overview | Monitoring board |
| --- | --- |
| ![Voice terminal, servo, monitoring board and flow meter](./pic/硬件总览.jpg) | ![Monitoring board and temperature probe leads](./pic/信息采集_硬件.jpg) |
| The voice terminal and speaker sit at the top. The servo is at the upper left and the flow meter at the lower left. | The controller reads the sensors, displays values on the OLED and connects to Wi-Fi through an ESP8266-01S. |

![Dam monitoring, temperature control and the separate voice assistant](./系统架构图/System%20Architecture.png)

## Project introduction video

The original demonstration is larger than GitHub's 100 MB file limit, so it is split into six parts without re-encoding.

1. [Part 1](./media/demo-part-00.mp4)
2. [Part 2](./media/demo-part-01.mp4)
3. [Part 3](./media/demo-part-02.mp4)
4. [Part 4](./media/demo-part-03.mp4)
5. [Part 5](./media/demo-part-04.mp4)
6. [Part 6](./media/demo-part-05.mp4)

Play the same parts on the [project page](https://chervin-l.github.io/iot-dam-environmental-monitoring/).

## Engineering results

### 1. Six temperature channels and OneNET telemetry

An STM32F103C8T6 reads six DS18B20 probes, a DHT11 temperature and humidity sensor, an MQ-2 smoke sensor and a photoresistor. It counts pulses from a YF-S201C flow meter to calculate flow rate and total volume. An ESP8266-01S connects to 2.4 GHz Wi-Fi and sends JSON device properties to OneNET over MQTT.

![OneNET device properties and individual update times](./pic/信息采集_物联网平台.jpg)

**Reading the dashboard.** At 13:51:05 on September 16, 2025, channels I1 through I6 showed **27.80, 28.40, 28.00, 28.20, 28.10 and 27.20 °C**. The highest and lowest readings differed by **1.20 °C**. Two seconds later, the flow meter reported **0.38 L** total volume and **0.00 L/min** instantaneous flow. The total records earlier flow. It cannot tell the operator whether water is flowing now.

This bench snapshot does not establish a core-to-surface temperature difference, measurement accuracy or long-term reliability. The second ball valve property displayed `undefined`, so its state remains unverified.

### 2. Remote monitoring in WeChat

The Mini Program queries OneNET over HTTPS for device status, ambient conditions, concrete and cooling-water temperatures, and valve status. In the video, the phone readings change after the sensor inputs change. The screenshot below shows a different case. The device is offline, yet earlier readings remain visible. Check both the connection status and the property timestamps before interpreting a value as current.

![WeChat DevTools, the property query and the phone interface](./pic/大坝%2BONENET小程序.jpg)

### 3. Three-probe control and servo response

The control board runs independently. A white servo arm makes the simulated valve motion visible. The [control firmware](./project%20code/water%20temperature%20control/User/main.c) applies the following rules.

| Probe readings | Firmware response |
| --- | --- |
| At least two probes are strictly above 28 °C | Drive the servo in one direction for 0.5 seconds, then restore the neutral pulse. |
| All three probes are strictly below 24 °C | Drive it in the opposite direction for 0.5 seconds, then restore the neutral pulse. |
| All other combinations | Hold the neutral pulse and clear the trigger flags. |

The firmware suppresses repeated commands while the same trigger remains active. The demonstration shows the direction of servo motion. It does not quantify how a physical valve opening affects water flow or concrete temperature. The thresholds apply only to the bench test.

![STM32 control board and SG90 servo](./pic/温控.jpg)

## Software simulation and voice experiments

The section and figure numbers below match the [Chinese design report](./作品介绍文档_物联网信息采集与ai助手.docx).

### 3.3 Proteus simulation

Before assembling the monitoring board, the team connected the MCU, temperature probes, flow signal source, buttons, relay and display in Proteus. A waveform generator simulated the flow meter’s output pulses. A virtual COM3/COM4 pair carried the simulated readings to XCOM. The team matched the baud rates and checked TX/RX routing and port availability.

![Figure 3.3. XCOM serial output on the left and the Proteus circuit on the right](./pic/proteus-xcom.png)

**Two findings from Figure 3.3**

- **Flow calculations and serial output updated.** Three successive flow rates were 10.60, 10.40 and 10.40 L/min. Total volume rose from 0.79 L to 0.97 L and then 1.14 L. These readings came from simulated pulses and cannot establish the accuracy of the physical meter.
- **Multi-probe temperature readings failed in simulation.** All five channels repeatedly showed about 4096 °C. Reconfiguring probe IDs and trying an earlier Proteus release did not resolve the issue. The team moved the 1-Wire test to the physical board. The OneNET screenshot above shows the six hardware channels.

### 3.4 AI voice assistant for water engineering and local knowledge base experiments

#### Local deployment and document retrieval

The experiment tested whether the assistant could retrieve relevant passages from uploaded water engineering documents. Ollama ran `deepseek-r1:1.5b` and an embedding model on the host. Docker Desktop and WSL hosted RAGFlow. After connecting the containers to the host’s model service, the team registered the models in RAGFlow, uploaded documents for parsing, linked the knowledge base to the assistant and configured its prompt.

| Figure 3.4. Image pull timeout | Figure 3.5. Container restart log |
| --- | --- |
| ![Registry timeout interrupted several image downloads](./pic/ragflow-pull.png) | ![Docker Compose started RAGFlow and its dependencies](./pic/ragflow-start.png) |

The team encountered a registry timeout and later a separate host port conflict. To resolve the port conflict, they changed the host mapping from 80 to 8080 and restarted the containers. Figure 3.6 shows all five containers running with a combined memory footprint of about 4.64 GB at that moment.

![Figure 3.6. RAGFlow container status and resource use in Docker Desktop](./pic/ragflow-status.png)

**Result.** The containers started, but subsequent tests encountered memory shortages, document parsing failures and service interruptions. The available records do not establish reliable passage retrieval or quantify answer accuracy.

#### Chervin voice demonstration

> How can we control temperature to prevent cracking in mass concrete?

The **01:44–02:58** segment shows the wake phrase, question and spoken reply. The terminal uses an ESP32-S3, microphone and speaker. The PC runs the Xiaozhi AI service with a role named Chervin. The design supports WebSocket or a combination of MQTT and UDP. In Figure 3.7, the log shows the application switching from `speaking` to `listening` and restoring audio input after playback.

![Figure 3.7. Xiaozhi AI desktop controls and voice state transitions](./pic/chervin-voice.png)

The demonstration shows the voice interaction cycle. The logs do not establish that the reply used the local knowledge base. The STM32 controls the valve independently. This repository documents the voice design and tests but does not include a standalone voice firmware project.

## Video guide

| Time | What to watch |
| --- | --- |
| 00:00–00:42 | Monitoring board, sensors, OLED and wireless module |
| 00:42–01:39 | OneNET connection, property refresh and changing WeChat readings |
| 01:39–01:44 | Servo movement in response to temperature changes |
| 01:44–02:58 | Voice terminal, wake phrase, question and reply |

## Debugging log and fixes

The records below come from Section 3.4 and Chapter 4 of the design report. They include workarounds and unresolved issues.

| Symptom | Investigation and action | Outcome |
| --- | --- | --- |
| Proteus and the serial monitor could not exchange data | Paired virtual ports COM3 and COM4, matched baud rates and checked TX/RX routing and port use. | Serial communication worked in simulation. |
| Proteus could not enumerate multiple 1-Wire probes | Reconfigured probe IDs, tried an earlier release and moved the test to hardware. | Multiple probes worked on the board. The simulation issue remained. |
| Adding the flow meter stalled temperature reads | Traced execution over USART1 and corrected the channel in the external interrupt handler. | The program resumed normal operation. |
| A USB port lost data connectivity after a powered CH340 connection change | Changed the wiring procedure to power down before connecting and check the power-up sequence. | The damaged port still supplied power. Data connectivity was not restored. |
| The CH340 could not communicate with an ESP32-CAM | Checked the supply and ground pins and switched to the module’s external connections. | Communication resumed. This was a separate peripheral test. |
| USART3 failed to communicate | Measured TX and corrected peripheral clock and prescaler initialization for USART1 and USART3. | The standalone serial test passed. |
| Serial text dropped characters while temperature values remained intact | Compared two transmit methods and moved reading and display logic back into the main function. | Workaround only. The cause of character loss remains unknown. |
| The ESP8266 uploaded from a serial tool but failed on the MCU | Checked the timer, JSON and 2.4 GHz network. After finding no TX output on PB10, switched to USART2 and reassigned sensor pins. | OneNET received device properties. |
| Docker port conflict and unstable document retrieval | Changed the host port from 80 to 8080, restarted the containers and checked document parsing and model services separately. | Containers started. Resource and stability issues remained. |

## Source code and tools

| Project | Entry points | Development tool |
| --- | --- | --- |
| Monitoring | [Keil project](./project%20code/IOT/Project/Template.uvprojx) · [Main loop](./project%20code/IOT/User/main.c) · [MQTT payload](./project%20code/IOT/User/ONENET/onenet.c) | Keil µVision 5 |
| Temperature control | [Keil project](./project%20code/water%20temperature%20control/Project/Template.uvprojx) · [Servo logic](./project%20code/water%20temperature%20control/User/main.c) | Keil µVision 5 |
| WeChat Mini Program | [Project directory](./project%20code/onenet_wx/) · [Device queries](./project%20code/onenet_wx/pages/index/index.js) | WeChat DevTools |

Open the two Keil projects separately. Verify pin assignments, timers and probe IDs before flashing. Check the OLED first, then the OneNET values and timestamps, and finally the phone display. Use your own Wi-Fi and OneNET settings. Remove passwords, device keys and access tokens before committing.
