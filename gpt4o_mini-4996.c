//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TEMP_SENSOR_FILE "/sys/class/thermal/thermal_zone0/temp"
#define MONITOR_INTERVAL 5  // seconds
#define TEMP_THRESHOLD 70000 // in millidegree Celsius (70.0°C)

void read_temperature(int *temperature) {
    int fd = open(TEMP_SENSOR_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open temperature sensor file");
        exit(EXIT_FAILURE);
    }

    char buffer[16];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read temperature sensor");
        close(fd);
        exit(EXIT_FAILURE);
    }
    
    buffer[bytes_read] = '\0'; // Null-terminate buffer
    *temperature = atoi(buffer); // Convert string to integer
    close(fd);
}

void log_temperature(int temperature) {
    FILE *logfile = fopen("temperature_log.txt", "a");
    if (logfile == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    fprintf(logfile, "[%s] Temperature: %d millidegrees Celsius\n", ctime(&now), temperature);
    fclose(logfile);
}

void check_threshold(int temperature) {
    if (temperature > TEMP_THRESHOLD) {
        fprintf(stderr, "Warning! Temperature exceeded threshold: %d millidegrees Celsius\n", temperature);
        // Add additional actions like sending alerts, etc.
    }
}

int main() {
    while (1) {
        int temperature;
        read_temperature(&temperature);
        printf("Current Temperature: %d millidegrees Celsius\n", temperature);
        
        log_temperature(temperature);
        check_threshold(temperature);
        
        sleep(MONITOR_INTERVAL); // Wait for the specified interval
    }

    return 0; // Just in case, although the loop never ends.
}