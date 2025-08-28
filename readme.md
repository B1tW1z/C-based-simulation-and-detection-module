# Ransomware Simulation & Detection Module

This project is a C++ based simulation and detection module that mimics ransomware-like behaviors in a safe test environment, and detects them with appropriate remediation suggestions. This will serve as a mini-version of a ransomware readiness system.

## Features

* Simulates **Backup & Shadow Copy Deletion** (shadow copy removal)
* Simulates **Ransom Note Flooding**
* Unified detection with alerting
* **Export detection logs in JSON/CSV** format for SIEM integration
* Lightweight, single binary

## Prerequisites

* **C++17 or later**
* Install JSON library:

```bash
sudo apt install nlohmann-json3-dev
```
## Build

```bash
g++ -std=c++17 -O2 -o ransomware_sim ransomware_sim.cpp
```

## Usage

```bash
./ransomware_sim <setup|backup|ransom|all> <test_directory>
```

* **setup** → Prepares test files and folders.
* **backup** → Simulates backup deletion.
* **ransom** → Simulates ransom note flooding.
* **all** → Runs both simulations sequentially.

Example:

```bash
./ransomware_sim setup ./test_env
./ransomware_sim all ./test_env
```

## Logs & Export

```bash
./ransomware_sim all test_env --export json
./ransomware_sim all test_env --export csv
./ransomware_sim all test_env --export both
```

* Default logs are saved in:

  * `ransomware_log.txt` – human-readable logs
  * `detection_export.json` – structured JSON log
  * `detection_export.csv` – CSV log for SIEM tools

Export is **automatically generated after each run**.


## Detection Logic

* **Backup Deletion Alert**: Triggered when ≥3 backups are deleted within 5 seconds.
* **Ransom Note Alert**: Triggered when ≥3 ransom notes are created within 5 seconds.

## Screenshots 

- **Compile**

![Compile](screenshots/compile.png "Compile")

- **Setup**

![Setup](screenshots/setup.png "Setup")

- **Simulation and Detection**

![Simulation and Detection](screenshots/sim%20and%20detect.png "Simulation and Detection")


---
