//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMP_HISTORY 100

struct temp_history {
    char timestamp[30];
    float temperature;
};

int main() {
    int num_sensors = 3;
    float temperatures[num_sensors];
    struct temp_history history[num_sensors][MAX_TEMP_HISTORY];
    int i, j, k;
    char input[100];
    char *token;
    FILE *fp;

    // Initialize temperature history
    for (i = 0; i < num_sensors; i++) {
        for (j = 0; j < MAX_TEMP_HISTORY; j++) {
            strcpy(history[i][j].timestamp, "N/A");
            history[i][j].temperature = -1.0;
        }
    }

    while (1) {
        // Get current temperature readings
        for (i = 0; i < num_sensors; i++) {
            sprintf(input, "cat /dev/sensor%d", i + 1);
            fp = popen(input, "r");
            fgets(input, 100, fp);
            pclose(fp);
            temperatures[i] = atof(input);
        }

        // Print current temperatures
        printf("Current temperatures:\n");
        for (i = 0; i < num_sensors; i++) {
            printf("Sensor %d: %.2f\n", i + 1, temperatures[i]);
        }

        // Update temperature history
        for (i = 0; i < num_sensors; i++) {
            strcpy(history[i][MAX_TEMP_HISTORY - 1].timestamp, "N/A");
            history[i][MAX_TEMP_HISTORY - 1].temperature = temperatures[i];
        }

        // Print temperature history
        printf("\nTemperature history:\n");
        for (i = 0; i < num_sensors; i++) {
            printf("Sensor %d:\n", i + 1);
            for (j = 0; j < MAX_TEMP_HISTORY; j++) {
                if (history[i][j].temperature == -1.0) {
                    printf("  %s: N/A\n", history[i][j].timestamp);
                } else {
                    printf("  %s: %.2f\n", history[i][j].timestamp, history[i][j].temperature);
                }
            }
        }

        // Wait for 5 seconds before next update
        sleep(5);
    }

    return 0;
}