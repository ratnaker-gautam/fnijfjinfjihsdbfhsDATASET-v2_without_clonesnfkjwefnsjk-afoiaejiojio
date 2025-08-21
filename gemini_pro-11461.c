//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <limits.h>
#include <time.h>
#include <math.h>

#define TEMP_PATH "/sys/class/thermal/thermal_zone0/temp"

// This function reads the temperature from the specified file.
// Returns -1 on error, or the temperature in millidegrees Celsius on success.
int read_temp(const char *path) {
    int fd;
    char buf[16];
    int n;

    // Open the file.
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        return -1;
    }

    // Read the file.
    n = read(fd, buf, sizeof(buf));
    if (n < 0) {
        close(fd);
        return -1;
    }

    // Close the file.
    close(fd);

    // Convert the temperature to millidegrees Celsius.
    int temp = atoi(buf) / 1000;

    // Return the temperature.
    return temp;
}

// This function monitors the temperature and prints it to the console.
// It sleeps for 1 second between readings.
void monitor_temp(const char *path) {
    while (1) {
        // Read the temperature.
        int temp = read_temp(path);

        // Print the temperature.
        printf("Temperature: %d mC\n", temp);

        // Sleep for 1 second.
        sleep(1);
    }
}

// This function is the main function of the program.
int main(int argc, char **argv) {
    // Check if the user specified a path to the temperature file.
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path_to_temp_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Monitor the temperature.
    monitor_temp(argv[1]);

    return EXIT_SUCCESS;
}