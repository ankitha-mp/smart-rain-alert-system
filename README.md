# 🌧️ IoT-Based Rain Alert System

An IoT-based rain monitoring and alert system that detects rainfall conditions using a **rain sensor**, while monitoring **temperature and humidity** using a **DHT11 sensor**. The sensor readings are displayed locally on a **16×2 I2C LCD** and remotely through the **RemoteXY mobile/cloud interface**.

The system analyzes the sensor readings and provides an indication of the current rain condition using a **RGB LED** and the RemoteXY dashboard.

## 🚀 Features

* 🌧️ Real-time rain detection using a rain sensor
* 🌡️ Temperature monitoring using DHT11
* 💧 Humidity monitoring using DHT11
* 📟 16×2 I2C LCD display
* 📱 Remote monitoring using RemoteXY
* ☁️ Wi-Fi/cloud connectivity through ESP8266
* 💡 RGB LED indication for rain conditions
* 🔄 Continuous real-time sensor monitoring
* 📊 Displays temperature, humidity, and rain sensor values remotely

## 🛠️ Hardware Components

| Component    | Purpose                                 |
| ------------ | --------------------------------------- |
| ESP8266      | Main controller and Wi-Fi communication |
| DHT11        | Temperature and humidity measurement    |
| Rain Sensor  | Rain/water detection                    |
| 16×2 I2C LCD | Local display                           |
| RGB LED      | Rain status indication                  |
| Jumper Wires | Circuit connections                     |
| Breadboard   | Prototyping                             |

## 💻 Software & Technologies

* Arduino IDE
* C/C++ (Arduino)
* ESP8266
* DHT11 Library
* LiquidCrystal_I2C Library
* RemoteXY
* Wi-Fi / Cloud Communication

## 🔌 Pin Configuration

| Component   | Pin                         |
| ----------- | --------------------------- |
| Rain Sensor | A0                          |
| DHT11 Data  | A1                          |
| I2C LCD     | SDA / SCL                   |
| RGB LED     | Configured through RemoteXY |

> Pin assignments may need to be changed depending on the ESP8266/Arduino board and circuit used.

## ⚙️ Working Principle

The system continuously reads data from three sensors/parameters:

1. **Rain Sensor**

   * Measures the rain/water detection value through an analog input.
   * The sensor value is used to determine the likelihood of rain.

2. **DHT11 Sensor**

   * Measures the surrounding temperature.
   * Measures relative humidity.

3. **Rain Prediction Logic**

   * The sensor readings are processed using predefined thresholds.
   * The system determines the current rain condition.

The results are displayed on the LCD and sent to the RemoteXY interface over Wi-Fi.

## 🌧️ Rain Detection Logic

The current implementation uses the following conditions:

| Condition                            | Status                |
| ------------------------------------ | --------------------- |
| Rain sensor < 300                    | Rain detected / `Now` |
| Humidity > 85% and Rain sensor < 700 | `High Chance`         |
| Humidity > 70%                       | `Maybe`               |
| Otherwise                            | `No`                  |

The RGB LED is also updated according to the detected condition.

> These thresholds are configurable and may need calibration depending on the rain sensor module, environment, and installation.

## 📱 Remote Monitoring

The project uses **RemoteXY** to provide a remote monitoring interface.

The dashboard displays:

* Temperature
* Humidity
* Rain sensor value
* Rain status indication
* RGB LED status

This allows sensor information to be monitored remotely through a Wi-Fi/cloud connection.

## 📟 LCD Output

The 16×2 LCD displays information similar to:

```text
T: 28.0 H: 75.0
Rain :Maybe
```

## 🔄 System Flow

```text
          ┌─────────────────┐
          │    ESP8266      │
          │  Main Controller│
          └────────┬────────┘
                   │
        ┌──────────┼──────────┐
        │          │          │
        ▼          ▼          ▼
   ┌────────┐ ┌────────┐ ┌────────────┐
   │ DHT11  │ │  Rain  │ │    LCD     │
   │Sensor  │ │ Sensor │ │ 16×2 I2C   │
   └───┬────┘ └───┬────┘ └────────────┘
       │          │
       └────┬─────┘
            ▼
    ┌──────────────────┐
    │ Sensor Processing│
    │ & Rain Detection │
    └────────┬─────────┘
             │
       ┌─────┴──────┐
       ▼            ▼
 ┌──────────┐  ┌────────────┐
 │ RGB LED  │  │ RemoteXY   │
 │ Indicator│  │ Cloud/App  │
 └──────────┘  └────────────┘
```

## 📂 Project Structure

```text
IoT-Rain-Alert-System/
│
├── IoT_Rain_Alert_System.ino
├── README.md
└── .gitignore
```

## ▶️ How to Run

1. Install the **Arduino IDE**.
2. Install the required libraries:

   * DHT sensor library
   * LiquidCrystal_I2C
   * RemoteXY
   * ESP8266 board package
3. Connect the sensors according to the circuit configuration.
4. Open `IoT_Rain_Alert_System.ino`.
5. Configure your Wi-Fi credentials.
6. Configure your RemoteXY credentials.
7. Select the appropriate ESP8266 board and COM port.
8. Upload the program.
9. Open the LCD and RemoteXY interface to monitor the sensor readings.

## 🔐 Security

**Do not commit Wi-Fi passwords, API tokens, cloud tokens, or other credentials to GitHub.**

Before uploading the project, replace sensitive values with placeholders, for example:

```cpp
#define REMOTEXY_WIFI_SSID "YOUR_WIFI_SSID"
#define REMOTEXY_WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define REMOTEXY_CLOUD_TOKEN "YOUR_REMOTE_XY_TOKEN"
```

For a production implementation, credentials should preferably be stored separately from the main source code.

## 🔮 Future Improvements

* Add a buzzer for audible rain alerts
* Store sensor readings in a cloud database
* Add historical temperature/humidity/rain graphs
* Implement automatic weather notifications
* Improve rain prediction using calibrated sensor thresholds
* Add mobile push notifications
* Add an automatic rainwater collection/roof-control mechanism
* Replace threshold-based prediction with a machine-learning model
* Add battery/solar power support

## 👨‍💻 Project Information

**Project:** IoT-Based Rain Alert System
**Platform:** ESP8266
**Programming Language:** C/C++
**Sensors:** DHT11 + Rain Sensor
**Communication:** Wi-Fi / RemoteXY
**Display:** 16×2 I2C LCD

## 📜 License

This project is available for educational and personal use. You may modify and improve it for your own projects.
