//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define TEMP_FILE "/sys/class/thermal/thermal_zone0/temp"
#define INTERVAL 5 // seconds

int main() {
    int fd;
    char buffer[1024];
    time_t last_time = time(NULL);
    float last_temp = 0;

    // Open the temperature file
    fd = open(TEMP_FILE, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Run the main loop
    while (1) {
        // Read the temperature
        
        if (read(fd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            return EXIT_FAILURE;
        }

        // Parse the temperature
        int temp = atoi(buffer);
        float temp_float = temp / 1000.0;

        // Print the temperature
        if (last_temp != temp_float) {
            printf("%s: %f\n", ctime(&last_time), temp_float);
            last_temp = temp_float;
            last_time = time(NULL);
        }

        // Sleep for a bit
        sleep(INTERVAL);
    }

    // Close the temperature file
    close(fd);

    return EXIT_SUCCESS;
}