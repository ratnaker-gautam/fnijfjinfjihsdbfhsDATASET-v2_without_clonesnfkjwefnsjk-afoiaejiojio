//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: Cyberpunk
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <time.h>

#define TEMP_FILE "/sys/class/thermal/thermal_zone0/temp"

int main() {
    int fd;
    char buf[1024];
    ssize_t len;
    time_t now;
    struct tm *tm;
    float temp;

    fd = open(TEMP_FILE, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    while (1) {
        len = read(fd, buf, sizeof(buf));
        if (len == -1) {
            perror("read");
            close(fd);
            return EXIT_FAILURE;
        }

        buf[len] = '\0';

        temp = (float)atoi(buf) / 1000.0;

        now = time(NULL);
        tm = localtime(&now);

        printf("\x1b[2J");
        printf("\x1b[H");
        printf("=============================================================\n");
        printf("=   HEAT HACKERS:  Cyberpunk Temperature Monitoring System   =\n");
        printf("=============================================================\n");
        printf("\n");
        printf("  Current Time:  %s\n", asctime(tm));
        printf("\n");
        printf("  CPU Temperature:\n");
        printf("    %.2f degrees Celsius (%s)\n", temp, (temp > 80.0) ? "\x1b[31mOVERHEATING\x1b[0m" : "");
        printf("\n");

        sleep(1);
    }

    close(fd);

    return EXIT_SUCCESS;
}