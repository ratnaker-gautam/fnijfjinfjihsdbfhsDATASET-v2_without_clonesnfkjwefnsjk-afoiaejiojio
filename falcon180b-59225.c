//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP 0

struct TempData {
    float temp;
    time_t time;
};

void get_temp(float *temp) {
    // get temperature from sensor and store in temp
    *temp = (rand() % MAX_TEMP) + MIN_TEMP;
}

void store_temp(struct TempData *temp_data) {
    // store temperature data in file or database
    FILE *f = fopen("temp_data.txt", "a");
    if (f!= NULL) {
        fprintf(f, "%f,%ld\n", temp_data->temp, temp_data->time);
        fclose(f);
    }
}

void print_temp(struct TempData *temp_data) {
    // print temperature data to console
    printf("Temperature: %.2f (recorded at %s)\n", temp_data->temp, ctime(&temp_data->time));
}

int main() {
    // initialize variables
    struct TempData temp_data;
    time_t current_time = time(NULL);

    while (1) {
        // get current temperature
        get_temp(&temp_data.temp);

        // store temperature data
        temp_data.time = current_time;
        store_temp(&temp_data);

        // print temperature data
        print_temp(&temp_data);

        // wait for 1 second before getting next temperature
        sleep(1);
    }

    return 0;
}