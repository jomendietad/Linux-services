// Define this to enable POSIX functions like sigaction
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

// Global flag to control the main loop
volatile sig_atomic_t running = 1;

// Signal handler for SIGTERM
void handle_sigterm(int signum) {
    (void)signum; // Mark as unused
    // Set the flag to 0 to gracefully exit the main loop
    running = 0;
}

// Function to log a message with a timestamp
void log_message(FILE *logfile, const char *message) {
    time_t now;
    time(&now);
    char time_buf[sizeof("2011-10-08T07:07:09Z")];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%dT%H:%M:%SZ", gmtime(&now));
    fprintf(logfile, "%s | %s\n", time_buf, message);
    fflush(logfile); // Ensure the log is written immediately
}

int main(int argc, char *argv[]) {
    // --- CONFIGURATION DEFAULTS ---
    char *logfile_path = "/tmp/sensor_logger.log";
    char *device_path = "/dev/urandom";
    int interval = 5; // seconds

    // --- ARGUMENT PARSING START ---
    // Loop through command-line arguments to override defaults
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--interval") == 0 && i + 1 < argc) {
            interval = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--logfile") == 0 && i + 1 < argc) {
            logfile_path = argv[++i];
        } else if (strcmp(argv[i], "--device") == 0 && i + 1 < argc) {
            device_path = argv[++i];
        }
    }
    // --- ARGUMENT PARSING END ---

    // Set up signal handling for graceful shutdown
    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.sa_handler = handle_sigterm;
    if (sigaction(SIGTERM, &action, NULL) != 0) {
        perror("Failed to register SIGTERM handler");
        return 1;
    }

    // Open the log file (with fallback logic)
    FILE *logfile = fopen(logfile_path, "a");
    if (!logfile) {
        fprintf(stderr, "Warning: Could not open primary log file '%s': %s. Attempting fallback.\n", logfile_path, strerror(errno));
        const char* fallback_path = "/var/tmp/sensor_logger.log";
        logfile = fopen(fallback_path, "a");
        if (!logfile) {
            perror("Fatal: Could not open log file in primary or fallback path");
            return 1;
        }
        logfile_path = (char*)fallback_path; // Update path for logging
    }

    log_message(logfile, "Service started.");

    // Open the mock sensor device
    FILE *sensor_device = fopen(device_path, "r");
    if (!sensor_device) {
        char error_buf[256];
        snprintf(error_buf, sizeof(error_buf), "Fatal: Could not open sensor device %s", device_path);
        perror(error_buf);
        log_message(logfile, error_buf);
        fclose(logfile);
        return 1;
    }

    // Main loop
    while (running) {
        unsigned int sensor_value;
        if (fread(&sensor_value, sizeof(sensor_value), 1, sensor_device) != 1) {
            log_message(logfile, "Warning: Failed to read from sensor device.");
        } else {
            char log_buf[64];
            snprintf(log_buf, sizeof(log_buf), "Sensor value: 0x%08X", sensor_value);
            log_message(logfile, log_buf);
        }
        sleep(interval);
    }

    // Graceful shutdown
    log_message(logfile, "Service stopping due to SIGTERM.");
    fclose(sensor_device);
    fclose(logfile);

    return 0;
}