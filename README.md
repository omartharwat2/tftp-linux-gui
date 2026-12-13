# TFTP Linux GUI

A professional, high-performance Qt 6 front-end for the `tftp-hpa` client and `tftpd-hpa` server on Linux. This tool provides a modern, engineering-focused interface for managing TFTP file transfers and system service configurations.

![Main Interface](res/screenshot1.png)

## Screenshots

| Client Tab | Server Tab |
|:---:|:---:|
| ![Client Tab](res/screenshot1.png) | ![Server Tab](res/screenshot2.png) |

## Features

### TFTP Client
- **One-Click Put**: Streamlined interface for sending files to remote devices.
- **Persistence**: Remembers the last used directory for faster workflow.
- **Automated Validation**: Verifies that `tftp-hpa` is correctly installed before attempting transfers.
- **Progress Tracking**: Visual status bar feedback and detailed activity logs.
- **Modern Logic**: Executes standard `tftp -m binary -c put` commands precisely as required for hardware/firmware updates.

### TFTP Server Management
- **System Integration**: Directly manages the system-wide `tftpd-hpa` daemon.
- **Config Management**: Reads and updates `/etc/default/tftpd-hpa` securely.
- **Action History**: All configuration changes and service restarts are recorded in the shared log.
- **Real-time Monitoring**: Automatically detects and logs changes to the server's ACTIVE/INACTIVE state.
- **Secure Elevation**: Uses `pkexec` for graphical root authentication when modifying system settings.

### UI & UX
- **Engineering Light Theme**: A clean, high-contrast interface inspired by professional hardware development tools.
- **Compact Layout**: Optimized window height and professional typography.
- **Smart Controls**: Action buttons intelligently enable only when valid inputs are detected.

## Requirements

The application relies on the standard HPA TFTP suite. You can install these on Debian/Ubuntu-based systems using:

```bash
sudo apt update
sudo apt install tftp-hpa tftpd-hpa
```

## Build Instructions

The project uses CMake and requires Qt 6 (Widgets). 

1. Ensure dependencies are installed:
   ```bash
   sudo apt install build-essential cmake qt6-base-dev ninja-build
   ```

2. Use the provided build script:
   ```bash
   ./build.sh
   ```

Alternatively, build manually:
```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/tftp_gui
```

## Installation

### Ubuntu / Debian (.deb)
If you have built the package (using `cpack`), you can install it using:
```bash
cd build
sudo dpkg -i tftp-gui-0.1-Linux.deb
```

This will install the application binary, the system icon, and create a desktop menu entry.

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.

---

**Developed by Omar Tharwat (Vartoulo Inc.)**
Location: Egypt | Website: [vartoulo.com](https://vartoulo.com) | Whatsapp: +201004992967
