\# Intelligent Temperature Controller 🌡️



An intelligent temperature monitoring and control system developed in C. The application simulates environmental temperature measurements, detects abnormal conditions, generates alerts, and automatically activates heating or cooling actions.



\## 📌 Project Overview



The Intelligent Temperature Controller is designed to monitor temperature conditions in environments such as greenhouses, server rooms, and homes.



The system continuously reads simulated temperature values, compares them with predefined thresholds, detects abnormal situations, records measurements, and generates statistical reports.



\## 🎯 Objectives



\- Simulate environmental temperature measurements.

\- Manage temperature thresholds through a configuration file.

\- Detect abnormal temperature conditions.

\- Generate multi-level alerts.

\- Prevent false alarms using consecutive measurement validation.

\- Automatically activate heating or cooling.

\- Record measurements with timestamps.

\- Calculate temperature statistics.

\- Generate a daily report containing measurements and alert information.



\## ⚙️ Main Features



\### 1. Configuration Management

Loads temperature settings from `data/config.txt`:

\- Minimum temperature threshold.

\- Maximum temperature threshold.

\- Measurement interval.



\### 2. Temperature Sensor Simulation

Simulates temperature measurements using random variations around an initial temperature.



\### 3. Decision Engine

Classifies temperature measurements as:

\- Too low.

\- Normal.

\- Too high.



\### 4. Advanced Alert System



The system supports three alert levels:



| Level | Severity | Temperature deviation |

|---|---|---|

| Level 1 | Warning | Up to 2°C |

| Level 2 | Moderate | Above 2°C and up to 5°C |

| Level 3 | Critical | Above 5°C |



Alerts require two consecutive abnormal measurements of the same type before confirmation.



\### 5. Automatic Climate Control



The actuator module simulates automatic environmental control:



\- Heating ON when temperature is below the minimum threshold.

\- Cooling ON when temperature exceeds the maximum threshold.

\- Heating and cooling OFF when temperature is normal.



\### 6. Measurement Logging



Every measurement is recorded in `data/temperature\_log.txt` with:

\- Date and time.

\- Temperature value.

\- Temperature status.



\### 7. Statistics and Daily Report



The application calculates:

\- Total number of measurements.

\- Minimum temperature.

\- Maximum temperature.

\- Average temperature.

\- Alert counts by severity.

\- Low-temperature and high-temperature alert counts.

\- Estimated total duration in confirmed alert states.



The report is generated in `rapport\_journalier.txt` when monitoring stops.



\## 🛠️ Technologies



\- Programming Language: C

\- Standard: C11

\- Compiler: GCC

\- Development Environment: Code::Blocks

\- Version Control: Git and GitHub



\## 📁 Project Structure



```text

temperature-controller/

│

├── data/

│   ├── config.txt

│   └── temperature\_log.txt

│

├── include/

│   ├── alerts.h

│   ├── actuator.h

│   ├── config.h

│   ├── decision.h

│   ├── logger.h

│   ├── sensor.h

│   └── statistics.h

│

├── src/

│   ├── alerts.c

│   ├── actuator.c

│   ├── config.c

│   ├── decision.c

│   ├── logger.c

│   ├── main.c

│   ├── sensor.c

│   └── statistics.c

│

├── reports/

├── tests/

├── Makefile

└── README.md

```



\## 🚀 Compilation and Execution



\### Requirements



\- GCC compiler.

\- Windows, Linux, or another compatible environment.

\- A terminal or command prompt.



\### Windows (Code::Blocks MinGW)



From the project root directory, compile using:



```cmd

"C:\\Program Files\\CodeBlocks\\MinGW\\bin\\gcc.exe" -Wall -Wextra -std=c11 -Iinclude src\\main.c src\\config.c src\\sensor.c src\\decision.c src\\alerts.c src\\logger.c src\\statistics.c src\\actuator.c -o temperature\_controller.exe

```



Run the application:



```cmd

temperature\_controller.exe

```



\### Linux



Compile using:



```bash

gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/config.c src/sensor.c src/decision.c src/alerts.c src/logger.c src/statistics.c src/actuator.c -o temperature\_controller

```



Run:



```bash

./temperature\_controller

```



\## 📊 Configuration



The configuration file is located at:



`data/config.txt`



Example:



```text

10.0 30.0 5

```



This represents:

\- Minimum temperature: 10°C.

\- Maximum temperature: 30°C.

\- Measurement interval: 5 seconds.



\## 📄 Generated Files



| File | Description |

|---|---|

| `data/temperature\_log.txt` | Historical temperature measurements |

| `rapport\_journalier.txt` | Temperature and alert summary |



The daily report is generated when the monitoring application is stopped using `Ctrl + C`.



\## 🧪 Testing



The system can be tested using different initial sensor temperatures.



Examples:

\- Normal temperature: 20°C.

\- Slightly abnormal temperature: 31°C.

\- Moderately abnormal temperature: 33°C.

\- Critically abnormal temperature: 36°C.



These values can be used to verify the alert system and automatic actuator behavior.



\## 👨‍💻 Project Team



Developed as an academic C programming project.



\## 📌 Future Improvements



\- Integration with a real temperature sensor.

\- Graphical monitoring dashboard.

\- Remote monitoring and notifications.

\- Automatic report generation at midnight.

\- Persistent historical statistics across application restarts.



\---



\*\*Intelligent Temperature Controller — C Programming Project\*\*

