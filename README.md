# BootForge

**A UART-based ESP32 Host Firmware Flasher**

BootForge is an ESP32-based host firmware flashing utility designed to program the flash memory of another ESP32 device using UART communication.

The project uses Espressif's `esp_serial_flasher` library to establish communication with the target's ROM bootloader and transfer firmware images directly from the host ESP32.

## Hardware Setup

The following diagram illustrates the UART communication and control connections between the host and target ESP32.

<img width="2160" height="2160" alt="bootforge" src="https://github.com/user-attachments/assets/d1e33741-5d15-44fb-9ca9-211dd3c2ee89" />


## Overview

BootForge follows a host-target architecture:

- **Host ESP32:** Runs the flashing application and stores the firmware binary.
- **Target ESP32:** Receives firmware through UART and programs it into its flash memory.

The host initializes the UART interface, establishes a connection with the target's download bootloader, and transfers firmware in fixed-size blocks.

## Architecture

```text
       HOST ESP32
  ┌─────────────────────┐
  │  Firmware Binary    │
  │    (hello_world)    │
  └──────────┬──────────┘
             │
  ┌──────────▼──────────┐
  │   Host Flasher      │
  │    Application      │
  └──────────┬──────────┘
             │
  ┌──────────▼──────────┐
  │   ESP Loader API    │
  │  esp_serial_flasher │
  └──────────┬──────────┘
             │
          UART
             │
  ┌──────────▼──────────┐
  │  Target ESP32       │
  │  ROM Bootloader     │
  └──────────┬──────────┘
             │
  ┌──────────▼──────────┐
  │    SPI Flash        │
  │  Firmware Storage   │
  └─────────────────────┘
```

## Features

- UART-based communication between host and target ESP32.
- Target connection through the ESP32 ROM download bootloader.
- Embedded firmware binary stored within the host application.
- Block-based firmware transmission.
- Configurable flash offset and block size.
- Flash verification after writing.
- Target reset after successful flashing.
- Error reporting through ESP-IDF logging.

## Hardware Configuration

The current implementation uses UART2 on the host ESP32.

| Signal | Host ESP32 GPIO |
|---|---|
| UART TX | GPIO 17 |
| UART RX | GPIO 16 |
| Target Reset (EN) | GPIO 25 |
| Target Boot | GPIO 26 |
| UART Baud Rate | 115200 |

**Hardware connections:**

- Host TX → Target RX
- Host RX → Target TX
- Host GND → Target GND
- Host GPIO 25 → Target EN
- Host GPIO 26 → Target BOOT

## Software Requirements

- ESP-IDF development framework.
- ESP32 development board for the host.
- ESP32 development board for the target.
- Espressif `esp_serial_flasher` component.
- Firmware binary to be flashed.

## Firmware Flashing Workflow

1. Initialize the ESP loader and UART communication interface.
2. Prepare the target ESP32 in download mode.
3. Establish communication with the target bootloader.
4. Configure the firmware flashing parameters.
5. Initialize the flash writing operation.
6. Divide the firmware image into 4096-byte blocks.
7. Transmit each block using the ESP loader API.
8. Complete the flashing operation and verify the written firmware.
9. Reset the target ESP32 after successful verification.

## Flash Configuration

| Parameter | Value |
|---|---|
| Flash Offset | `0x10000` |
| Block Size | `4096 bytes` |
| UART Baud Rate | `115200` |
| Firmware Image | `hello_world.bin` |
| Flash Verification | Enabled |

The firmware binary is linked into the host application using binary start and end symbols.

## Project Structure

```text
BootForge/
│
├── main/
│   └── host_bootloader2.c
│
├── components/
│   └── esp_serial_flasher/
│
├── bootforge.png
├── CMakeLists.txt
├── sdkconfig
└── README.md
```

## Building and Running

Clone the repository:

```bash
git clone <repository-url>
cd BootForge
```

Configure the ESP-IDF environment:

```bash
idf.py set-target esp32
```

Build the project:

```bash
idf.py build
```

Flash the application onto the host ESP32:

```bash
idf.py flash
```

Monitor execution logs:

```bash
idf.py monitor
```

Ensure that `hello_world.bin` is included in the host application's build configuration.

## Current Limitations

- Firmware transmission uses a predefined embedded binary.
- Flash offset and block size are statically configured.
- Target download mode requires manual intervention.
- Firmware readback and backup are not implemented.
- Dynamic firmware selection is not implemented.

## Future Development

- [ ] Automatic target bootloader entry.
- [ ] Dynamic firmware selection.
- [ ] Configurable flash addresses and block sizes.
- [ ] Firmware readback and backup.
- [ ] Flash memory and chip identification.
- [ ] Firmware integrity checking using SHA-256.
- [ ] Firmware comparison and version management.
- [ ] Improved error handling and transfer progress reporting.

## License

To be decided.
