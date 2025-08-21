//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/sysinfo.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LEN 50
#define MAX_SENSOR_VALUE_LEN 20

typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    char value[MAX_SENSOR_VALUE_LEN];
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int sensor_count = 0;

void add_sensor(char* name, char* value) {
    if (sensor_count >= MAX_SENSORS) {
        printf("Error: Maximum sensors reached.\n");
        return;
    }
    strcpy(sensors[sensor_count].name, name);
    strcpy(sensors[sensor_count].value, value);
    sensor_count++;
}

void print_sensors() {
    printf("Temperature Sensors:\n");
    for (int i = 0; i < sensor_count; i++) {
        printf("%s: %s\n", sensors[i].name, sensors[i].value);
    }
}

int main() {
    add_sensor("CPU", "50");
    add_sensor("GPU", "60");
    add_sensor("HDD", "40");
    add_sensor("RAM", "30");
    add_sensor("Motherboard", "45");
    add_sensor("PSU", "35");
    add_sensor("Case", "25");
    add_sensor("SSD", "20");
    add_sensor("Network", "15");
    add_sensor("Fan", "10");
    print_sensors();
    return 0;
}