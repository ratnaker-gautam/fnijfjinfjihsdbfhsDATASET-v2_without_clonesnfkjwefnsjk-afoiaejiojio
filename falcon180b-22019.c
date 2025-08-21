//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define TEMP_SENSOR "/dev/temp0"
#define MAX_TEMP 1000
#define MIN_TEMP -1000
#define THRESHOLD 500
#define ALERT_FILE "/var/log/temp_alert.log"

int main(void) {
    int temp_fd = open(TEMP_SENSOR, O_RDONLY);
    if (temp_fd == -1) {
        printf("Error opening temperature sensor\n");
        exit(1);
    }

    while (1) {
        struct timeval current_time;
        gettimeofday(&current_time, NULL);
        int temp = read(temp_fd, NULL, 0);
        float temp_celsius = (float)temp / 10.0;

        if (temp_celsius > MAX_TEMP) {
            printf("Temperature too high: %d C\n", temp_celsius);
            log_alert(ALERT_FILE, "Temperature too high");
        } else if (temp_celsius < MIN_TEMP) {
            printf("Temperature too low: %d C\n", temp_celsius);
            log_alert(ALERT_FILE, "Temperature too low");
        } else if (temp_celsius > THRESHOLD) {
            printf("Temperature is high: %d C\n", temp_celsius);
        } else if (temp_celsius < THRESHOLD) {
            printf("Temperature is low: %d C\n", temp_celsius);
        } else {
            printf("Temperature is normal: %d C\n", temp_celsius);
        }

        usleep(100000);
    }

    return 0;
}

void log_alert(char *file, char *message) {
    time_t now = time(NULL);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    FILE *fp = fopen(file, "a");
    if (fp!= NULL) {
        fprintf(fp, "%s: %s\n", timestamp, message);
        fclose(fp);
    }
}