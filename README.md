# Systemd Mock Sensor Logger

This project is an assignment for an Embedded Linux course. It implements a `systemd` service that periodically reads data from a mock sensor and logs it to a file with a timestamp.

The core application is written in C and managed by a `systemd` unit file. The project was developed with the assistance of an AI, and the development process is documented in the `ai/` directory.

## Features

-   **Mock Sensor Reading**: Reads random data from a configurable device (default: `/dev/urandom`).
-   **Configurable via CLI**: Sampling interval, log file path, and sensor device can be set with command-line flags.
-   **Timestamped Logging**: Logs sensor values with an ISO-8601 timestamp.
-   **Log File Fallback**: Logs to a primary path by default, with a fallback to `/var/tmp/sensor_logger.log` if the primary path is not writable.
-   **Systemd Service**: Runs as a background service managed by `systemd`.
-   **Graceful Shutdown**: Handles `SIGTERM` to ensure clean shutdown and prevent data loss.
-   **Automatic Restarts**: The service is configured to restart automatically on failure.

---

## 1. Clone & Build

### Prerequisites

-   A Linux environment with `systemd`.
-   `git` for cloning the repository.
-   `gcc` compiler and `make` for building the project.

### Build Steps

1.  **Clone the repository:**
    ```bash
    git clone <repository-url>
    cd linux-services
    ```

2.  **Build the program:**
    Run `make` to compile the source code.
    ```bash
    make
    ```

    This command compiles `src/sensor_logger.c` and places the executable at the path below.

-   **Produced Artifact:** `./build/sensor_logger`

---

## 2. Install & Enable

These commands require `sudo` privileges as they modify system directories.

1.  **Install the binary:**
    Copy the compiled program to a standard location in the system's PATH.
    ```bash
    sudo cp build/sensor_logger /usr/local/bin/
    ```

2.  **Install the systemd unit file:**
    Copy the service file to the systemd directory.
    ```bash
    sudo cp systemd/sensor_logger.service /etc/systemd/system/
    ```

3.  **Reload the systemd daemon:**
    Make systemd aware of the new service file.
    ```bash
    sudo systemctl daemon-reload
    ```

4.  **Enable and start the service:**
    The `--now` flag both enables the service to start at boot and starts it immediately.
    ```bash
    sudo systemctl enable --now sensor_logger.service
    ```

---

## 3. Configuration

The program's behavior can be configured via command-line flags. The `systemd` service file sets these to sensible defaults, but they can be customized by editing the unit file.

### Command-Line Interface

```
/usr/local/bin/sensor_logger [--interval <seconds>] [--logfile <path>] [--device <path>]
```

### Default Values (as set in `sensor_logger.service`)

-   **`--interval 5`**: The sampling interval in seconds.
-   **`--logfile /tmp/sensor_logger.log`**: The primary path for the log file.
-   **`--device /dev/urandom`**: The mock sensor device to read from.
    -   *Justification*: `/dev/urandom` is a standard, non-blocking source of pseudorandom data available on virtually all Linux systems. It is safe and sufficient for simulating sensor input without the risk of blocking, which could happen with `/dev/random`.
-   **Fallback Log File**: If the primary log file path is not writable, the program will automatically attempt to log to `/var/tmp/sensor_logger.log`.

To change these defaults, you can edit the `ExecStart` line in `/etc/systemd/system/sensor_logger.service` and then run `sudo systemctl daemon-reload`.

---

## 4. Testing

This section provides a series of tests to verify that the service is working correctly in different scenarios.

### 4.1 Verify Service Status (Happy Path)

This test confirms that the service is running and logging to its primary log file under normal conditions.

1.  **Check if the service is active:**
    ```bash
    systemctl status sensor_logger.service
    ```
    The output should show the service as `active (running)`. You should also see the full command with its arguments in the process list.

2.  **Check the log file:**
    After waiting for a few seconds, view the log file to see the sensor readings.
    ```bash
    tail -f /tmp/sensor_logger.log
    ```
    You should see new lines appearing at the interval you configured (e.g., every 5 seconds):
    ```
    2025-10-02T04:36:15Z | Sensor value: 0xDE674002
    2025-10-02T04:36:20Z | Sensor value: 0x51F465B2
    ```

### 4.2 Test Log File Fallback Path

This test simulates a scenario where the primary log path (`/tmp/sensor_logger.log`) is not writable, forcing the service to use its fallback path (`/var/tmp/sensor_logger.log`).

1.  **Stop the service and clean up the primary log:**
    ```bash
    sudo systemctl stop sensor_logger.service
    sudo rm /tmp/sensor_logger.log
    ```

2.  **Block the primary log path:**
    We will create a directory with the same name as the log file. This prevents the program from creating a file at that path.
    ```bash
    sudo mkdir /tmp/sensor_logger.log
    ```

3.  **Start the service again:**
    ```bash
    sudo systemctl start sensor_logger.service
    ```

4.  **Verify the fallback:**
    *   First, check the system journal for the warning message.
        ```bash
        journalctl -u sensor_logger.service | grep "Attempting fallback"
        ```
        You should see the warning: `Warning: Could not open primary log file '/tmp/sensor_logger.log': Is a directory. Attempting fallback.`

    *   Next, check that logs are being written to the fallback path.
        ```bash
        tail -f /var/tmp/sensor_logger.log
        ```
        You should see new log entries appearing here.

5.  **Clean up after the test:**
    ```bash
    sudo systemctl stop sensor_logger.service
    sudo rm -rf /tmp/sensor_logger.log
    sudo systemctl start sensor_logger.service
    ```

### 4.3 Test Graceful Shutdown (SIGTERM)

This test verifies that the service handles the `SIGTERM` signal correctly by shutting down cleanly.

1.  **Stop the service using `systemctl`:**
    ```bash
    sudo systemctl stop sensor_logger.service
    ```

2.  **Check the end of the log file:**
    ```bash
    tail /tmp/sensor_logger.log
    ```
    The last line in the log should be the graceful shutdown message, and there should be no partially written lines.
    ```
    ...
    2025-10-02T04:40:05Z | Sensor value: 0xABCD1234
    2025-10-02T04:40:05Z | Service stopping due to SIGTERM.
    ```

### 4.4 Test Failure Path (Invalid Device)

This test ensures the service fails fast and exits with a non-zero code if it encounters a fatal error during initialization, such as being unable to open its sensor device.

1.  **Stop the service:**
    ```bash
    sudo systemctl stop sensor_logger.service
    ```

2.  **Override the service command to use a non-existent device:**
    This command opens a temporary file to override the service configuration.
    ```bash
    sudo systemctl edit sensor_logger.service
    ```    In the editor that opens, add the following lines to change the device path, then save and close the file:
    ```ini
    [Service]
    ExecStart=
    ExecStart=/usr/local/bin/sensor_logger --device /dev/nonexistent
    ```
    *(Note: The empty `ExecStart=` is required to clear the old command before setting a new one).*

3.  **Reload the daemon and try to start the service:**
    ```bash
    sudo systemctl daemon-reload
    sudo systemctl start sensor_logger.service
    ```

4.  **Check the status:**
    The service should have failed to start.
    ```bash
    systemctl status sensor_logger.service
    ```
    The output will show a `failed` state and a non-zero `status=1/FAILURE`.

5.  **Check the journal for the error message:**
    ```bash
    journalctl -u sensor_logger.service
    ```
    You will see the fatal error message from the program: `Fatal: Could not open sensor device /dev/nonexistent: No such file or directory`.

6.  **Clean up the override:**
    ```bash
    sudo systemctl revert sensor_logger.service
    sudo systemctl daemon-reload
    ```

### 4.5 Test Automatic Restart

This test verifies the `Restart=on-failure` directive by simulating an unexpected crash with `SIGKILL`.

1.  **Ensure the service is running:**
    ```bash
    sudo systemctl start sensor_logger.service
    ```

2.  **Find the Process ID (PID) of the service:**
    ```bash
    pgrep sensor_logger
    ```

3.  **Kill the process forcefully (replace `<PID>` with the actual ID):**
    `SIGKILL` (signal 9) cannot be caught, simulating a crash.
    ```bash
    sudo kill -9 <PID>
    ```

4.  **Check the status again, quickly:**
    ```bash
    systemctl status sensor_logger.service
    ```
    You will see that the service briefly entered a `failed` state but was automatically restarted by `systemd`. The "Active" time will have reset, and there will be a new PID. You can also check the log file to see a new "Service started" message.

---

## 5. Uninstall

1.  **Disable and stop the service:**
    ```bash
    sudo systemctl disable --now sensor_logger.service
    ```

2.  **Remove the installed files:**
    ```bash
    sudo rm /usr/local/bin/sensor_logger
    sudo rm /etc/systemd/system/sensor_logger.service
    ```

3.  **Reload the systemd daemon:**
    To make systemd forget about the removed service.
    ```bash
    sudo systemctl daemon-reload
    ```

4.  **(Optional) Clean the build artifacts:**
    ```bash
    make clean
    ```