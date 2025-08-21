//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SAMPLES 1000

typedef struct {
    char name[20];
    float temp;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors;

int main() {
    int i, j, k;
    char input[80];
    char *token;
    float temp;

    num_sensors = 0;

    // Read in sensor names and temperatures
    printf("Enter sensor names and temperatures, separated by spaces:\n");
    fgets(input, 80, stdin);
    token = strtok(input, " ");
    while (token!= NULL) {
        strcpy(sensors[num_sensors].name, token);
        sensors[num_sensors].temp = atof(strtok(NULL, " "));
        num_sensors++;
        if (num_sensors >= MAX_SENSORS) {
            printf("Maximum number of sensors reached!\n");
            exit(1);
        }
        token = strtok(NULL, " ");
    }

    // Monitor temperatures
    for (i = 0; i < MAX_SAMPLES; i++) {
        printf("\nSample %d:\n", i+1);
        for (j = 0; j < num_sensors; j++) {
            temp = sensors[j].temp;
            for (k = 0; k < 20; k++) {
                if (temp < 0) {
                    printf("-");
                } else if (temp > 0) {
                    printf("+");
                } else {
                    printf(" ");
                }
                temp += 0.05;
            }
            printf("\n");
        }
        sleep(1);
    }

    return 0;
}