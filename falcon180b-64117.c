//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_SENSORS 5
#define SENSOR_NAME_MAX_LEN 32
#define SENSOR_VALUE_MAX_LEN 8

typedef struct {
    char name[SENSOR_NAME_MAX_LEN];
    int fd;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void read_sensor_value(sensor_t *sensor) {
    char buf[SENSOR_VALUE_MAX_LEN];
    int n;

    n = read(sensor->fd, buf, SENSOR_VALUE_MAX_LEN);
    if (n > 0) {
        buf[n - 1] = '\0';
        printf("%s: %s\n", sensor->name, buf);
    } else {
        printf("Error reading %s\n", sensor->name);
    }
}

void monitor_sensors() {
    for (int i = 0; i < num_sensors; i++) {
        read_sensor_value(&sensors[i]);
        usleep(500000); // Sleep for 500ms between readings
    }
}

void add_sensor(char *name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Maximum number of sensors reached\n");
        return;
    }

    int fd = open(name, O_RDONLY);
    if (fd == -1) {
        printf("Error opening %s\n", name);
        return;
    }

    sensor_t sensor = {
       .name = strdup(name),
       .fd = fd
    };

    sensors[num_sensors++] = sensor;
}

int main() {
    add_sensor("/sys/class/thermal/thermal_zone0/temp");
    add_sensor("/sys/class/power_supply/BAT0/temp");

    while (1) {
        monitor_sensors();
        sleep(1);
    }

    return 0;
}