//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

// ASCII art depicting a thermometer
const char *thermometer[] = {
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "         |\n",
    "_________\n",
};

// Function to get the current RAM usage
unsigned long get_ram_usage() {
    // Open the /proc/meminfo file
    int fd = open("/proc/meminfo", O_RDONLY);
    if (fd < 0) {
        perror("open(/proc/meminfo)");
        exit(1);
    }

    // Read the file into a buffer
    char buffer[4096];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("read(/proc/meminfo)");
        exit(1);
    }

    // Close the file
    close(fd);

    // Parse the buffer to get the total RAM usage
    unsigned long total_ram = 0;
    char *line = strtok(buffer, "\n");
    while (line != NULL) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            char *value = strtok(line + 9, " ");
            total_ram = strtoul(value, NULL, 10);
            break;
        }
        line = strtok(NULL, "\n");
    }

    // Return the total RAM usage
    return total_ram;
}

// Function to display the RAM usage thermometer
void display_thermometer(unsigned long ram_usage) {
    // Calculate the percentage of RAM usage
    float percentage_usage = (float)ram_usage / 1024.0 / 1024.0;

    // Determine the height of the thermometer
    int height = (int)(percentage_usage * 40);

    // Print the thermometer
    for (int i = 0; i < height; i++) {
        printf("%s", thermometer[i]);
    }

    // Print the remaining space in the thermometer
    for (int i = height; i < 40; i++) {
        printf("         |\n");
    }
}

int main() {
    // Get the current RAM usage
    unsigned long ram_usage = get_ram_usage();

    // Display the RAM usage thermometer
    display_thermometer(ram_usage);

    return 0;
}