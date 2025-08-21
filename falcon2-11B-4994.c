//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

// Read a line from a file descriptor and return it as a string
char *read_line(int fd) {
    char buffer[256];
    ssize_t nread;
    while ((nread = read(fd, buffer, 256)) > 0) {
        buffer[nread] = '\0';
        return buffer;
    }
    return NULL;
}

// Get the current CPU temperature in degrees Celsius
double get_temperature() {
    int cpu_fd;
    double temperature;
    char *line = read_line(0);
    if (!line) {
        perror("Failed to read line from /proc/stat");
        return -1;
    }
    char *temp = strstr(line, "temp1_input");
    if (!temp) {
        perror("Failed to find temperature string in /proc/stat");
        return -1;
    }
    temp += 11;
    char *endptr;
    temperature = strtod(temp, &endptr);
    if (endptr == temp) {
        perror("Failed to parse temperature string in /proc/stat");
        return -1;
    }
    return temperature;
}

// Print out the current CPU temperature in degrees Celsius
void print_temperature() {
    printf("CPU temperature: %.2f degrees Celsius\n", get_temperature());
}

int main() {
    while (1) {
        print_temperature();
        sleep(10);
    }
    return 0;
}