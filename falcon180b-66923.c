//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define TEMP_INTERVAL 5 //seconds

struct temperature {
    time_t timestamp;
    double temperature;
};

int main() {
    struct temperature temperatures[MAX_TEMPERATURES];
    int num_temperatures = 0;
    FILE *file;
    char filename[50];
    time_t current_time;
    double current_temperature;

    srand(time(NULL));
    current_time = time(NULL);

    while(1) {
        current_temperature = rand() % 50 + 10; //simulate random temperature between 10 and 60 degrees Celsius
        printf("Current temperature: %.2lf\n", current_temperature);

        if(num_temperatures >= MAX_TEMPERATURES) {
            num_temperatures = 0;
        }

        temperatures[num_temperatures].timestamp = current_time;
        temperatures[num_temperatures].temperature = current_temperature;
        num_temperatures++;

        sprintf(filename, "temperature_%d.csv", num_temperatures);
        file = fopen(filename, "w");

        if(file == NULL) {
            printf("Error creating file!\n");
            exit(1);
        }

        fprintf(file, "Timestamp, Temperature\n");
        for(int i=0; i<num_temperatures; i++) {
            fprintf(file, "%ld, %.2lf\n", temperatures[i].timestamp, temperatures[i].temperature);
        }

        fclose(file);

        sleep(TEMP_INTERVAL);
        current_time = time(NULL);
    }

    return 0;
}