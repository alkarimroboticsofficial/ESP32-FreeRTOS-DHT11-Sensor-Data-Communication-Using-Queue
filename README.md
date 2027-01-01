# 🌡️ ESP32 FreeRTOS – DHT11 Sensor Data Communication Using Queue

## Project Overview

This project demonstrates **FreeRTOS Queue Communication** using an ESP32 and a DHT11 temperature and humidity sensor.

Two independent FreeRTOS tasks are created to handle sensor data acquisition and data processing.

- **Reading Task:** Reads temperature and humidity values from the DHT11 sensor and sends the data structure to a FreeRTOS queue.
- **Writing Task:** Receives sensor data from the queue and displays temperature and humidity readings on the Serial Monitor.

A FreeRTOS queue is used to safely transfer multiple sensor values between tasks without directly sharing sensor data.

This project demonstrates inter-task communication using a structure (`struct`) and a FreeRTOS queue.

---

## Hardware Requirements

- ESP32 Development Board
- DHT11 Temperature and Humidity Sensor
- Jumper Wires
- Breadboard

---

## Circuit Connections

| DHT11 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 14 |
| GND | GND |

**Note:** If you are using a bare DHT11 sensor instead of a module, an appropriate pull-up resistor is required on the DATA line.

---

## Project Architecture

The project uses two FreeRTOS tasks and one queue.

```text
          DHT11 Sensor
                |
                |
         Reading Task
                |
                |
        Read Temperature
        Read Humidity
                |
                |
          FreeRTOS Queue
                |
                |
         Writing Task
                |
                |
          Serial Monitor
                |
                |
        Display Sensor Data
```

---

## Working Principle

### 1. Reading Task

The reading task continuously reads temperature and humidity from the DHT11 sensor.

Operations:

1. Read temperature using `dht.readTemperature()`.
2. Read humidity using `dht.readHumidity()`.
3. Check whether the sensor readings are valid.
4. Store both values in a structure.
5. Send the structure to the FreeRTOS queue.
6. Wait for one second before the next reading.

### 2. Writing Task

The writing task receives sensor data from the queue.

Operations:

1. Wait for data using `xQueueReceive()`.
2. Receive the temperature and humidity structure.
3. Extract the temperature value.
4. Extract the humidity value.
5. Display both values on the Serial Monitor.

---

## Data Structure

A structure is used to combine temperature and humidity into a single data object.

```cpp
struct sensordata {
    float temperature;
    float humidity;
};
```

Instead of sending two separate variables, the entire structure is transferred through the queue.

---

## FreeRTOS Queue Implementation

### Queue Creation

```cpp
myqueue = xQueueCreate(5, sizeof(sensordata));
```

Explanation:

- `5` = Queue can store five data items.
- `sizeof(sensordata)` = Size of each queue item.
- `myqueue` = Queue handle.

### Sending Data

```cpp
xQueueSend(myqueue, &sender, portMAX_DELAY);
```

The reading task sends the sensor data structure into the queue.

### Receiving Data

```cpp
xQueueReceive(myqueue, &recever, portMAX_DELAY);
```

The writing task receives the structure from the queue.

---

## FreeRTOS APIs Used

| Function | Purpose |
|---|---|
| `xTaskCreate()` | Creates a FreeRTOS task |
| `xQueueCreate()` | Creates a queue |
| `xQueueSend()` | Sends data to the queue |
| `xQueueReceive()` | Receives data from the queue |
| `vTaskDelay()` | Delays task execution |
| `portMAX_DELAY` | Waits indefinitely for queue availability |

---

## Expected Serial Monitor Output

```text
DHT11 Started

Temperature: 25.00 °C
Humidity: 60.00 %

Temperature: 26.00 °C
Humidity: 61.00 %

Temperature: 26.00 °C
Humidity: 62.00 %
```

*Values are examples; actual readings depend on the environment.*

---

## Required Libraries

Install the following library through Arduino Library Manager:

- DHT sensor library by Adafruit
- Adafruit Unified Sensor

Built-in ESP32 libraries:

- Arduino.h
- FreeRTOS

---

## Software Requirements

- Arduino IDE or Visual Studio Code
- PlatformIO
- ESP32 Arduino Framework
- Serial Monitor (115200 baud)

---

## Learning Outcomes

Through this project, you will learn:

- FreeRTOS multitasking on ESP32.
- Creating multiple independent tasks.
- Inter-task communication.
- FreeRTOS queue creation and management.
- Sending structures between tasks.
- Receiving data from queues.
- Sensor interfacing using DHT11.
- Task synchronization using blocking queue operations.

---

## Future Improvements

- Display sensor readings on an SSD1306 OLED.
- Add Wi-Fi connectivity.
- Send sensor readings to an MQTT broker.
- Upload data to an IoT dashboard.
- Add temperature and humidity alerts.
- Implement multiple sensor tasks.
- Use queues to communicate between multiple sensor modules.

---

## Author

**Muhammad Zulqarnain**

Robotics Engineer

Embedded Systems | IoT | FreeRTOS | Robotics | Industrial Automation

GitHub: https://github.com/thecodingbot1122

---

## License

This project is licensed under the MIT License.
