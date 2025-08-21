//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <time.h>
#include <math.h>

#define TEMP_FILE "/sys/class/hwmon/hwmon0/temp1_input"

/* Function to read the temperature from the specified file */
int read_temperature(char *filename)
{
    int fd, temp;
    char buf[16];

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    if (read(fd, buf, sizeof(buf)) < 0) {
        perror("read");
        close(fd);
        return -1;
    }

    close(fd);

    temp = atoi(buf);
    return temp;
}

/* Function to print the temperature in a human-readable format */
void print_temperature(int temp)
{
    float temp_c, temp_f;

    temp_c = temp / 1000.0;
    temp_f = temp_c * 1.8 + 32;

    printf("Temperature: %0.2f°C (%0.2f°F)\n", temp_c, temp_f);
}

/* Main function */
int main(int argc, char **argv)
{
    int temp;

    while (1) {
        temp = read_temperature(TEMP_FILE);
        if (temp < 0) {
            perror("read_temperature");
            return EXIT_FAILURE;
        }

        print_temperature(temp);

        sleep(1);
    }

    return EXIT_SUCCESS;
}