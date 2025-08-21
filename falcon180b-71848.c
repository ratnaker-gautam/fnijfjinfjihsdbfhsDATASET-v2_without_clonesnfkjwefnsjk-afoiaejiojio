//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10

typedef struct {
    char name[20];
    float temp;
} temp_sensor_t;

temp_sensor_t temp_sensors[MAX_TEMP_SENSORS];
int num_sensors = 0;

void add_temp_sensor(char* name) {
    if (num_sensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of temperature sensors reached.\n");
        return;
    }
    strcpy(temp_sensors[num_sensors].name, name);
    num_sensors++;
}

void remove_temp_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid temperature sensor index.\n");
        return;
    }
    num_sensors--;
    for (int i = index; i < num_sensors; i++) {
        strcpy(temp_sensors[i].name, temp_sensors[i+1].name);
        temp_sensors[i].temp = temp_sensors[i+1].temp;
    }
}

void update_temp_sensor(int index, float new_temp) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid temperature sensor index.\n");
        return;
    }
    temp_sensors[index].temp = new_temp;
}

void print_temp_sensors() {
    printf("Temperature sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", temp_sensors[i].name, temp_sensors[i].temp);
    }
}

int main() {
    srand(time(NULL));
    add_temp_sensor("CPU");
    add_temp_sensor("GPU");
    add_temp_sensor("Motherboard");
    add_temp_sensor("HDD");
    add_temp_sensor("SSD");
    add_temp_sensor("RAM");
    add_temp_sensor("PSU");
    add_temp_sensor("Case");
    add_temp_sensor("Ambient");
    print_temp_sensors();

    while (1) {
        system("clear");
        print_temp_sensors();
        sleep(1);
    }
    return 0;
}