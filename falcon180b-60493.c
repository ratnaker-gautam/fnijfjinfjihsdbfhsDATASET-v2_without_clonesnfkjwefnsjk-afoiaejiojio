//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define TEMP_SENSOR_FILE "/sys/class/thermal/thermal_zone0/temp"
#define THRESHOLD_FILE "/sys/class/thermal/thermal_zone0/trip_point_0_temp"
#define THRESHOLD_VALUE 60000

void set_threshold(int threshold) {
    char value[6];
    sprintf(value, "%d", threshold);
    FILE *file = fopen(THRESHOLD_FILE, "w");
    if (file == NULL) {
        printf("Error: could not open %s\n", THRESHOLD_FILE);
        exit(1);
    }
    fprintf(file, "%s", value);
    fclose(file);
}

int get_temperature() {
    char temp_buffer[10];
    FILE *file = fopen(TEMP_SENSOR_FILE, "r");
    if (file == NULL) {
        printf("Error: could not open %s\n", TEMP_SENSOR_FILE);
        exit(1);
    }
    fgets(temp_buffer, 10, file);
    fclose(file);
    return atoi(temp_buffer);
}

void send_notification(int temperature) {
    char notification_buffer[100];
    sprintf(notification_buffer, "CPU temperature is %d°C", temperature);
    system(notification_buffer);
}

int main() {
    set_threshold(THRESHOLD_VALUE);
    while (1) {
        int temperature = get_temperature();
        if (temperature >= THRESHOLD_VALUE) {
            send_notification(temperature);
        }
        sleep(10);
    }
    return 0;
}