//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 10

double get_temperature(void) {
    FILE *fp;
    char line[1024];
    double temp = 0.0;

    if ((fp = fopen("/sys/class/thermal/thermal_zone0/temp", "r")) == NULL) {
        perror("Error opening temperature file");
        exit(EXIT_FAILURE);
    }

    if (fgets(line, sizeof(line), fp) == NULL) {
        perror("Error reading temperature file");
        exit(EXIT_FAILURE);
    }

    temp = atof(line) / 1000.0;

    fclose(fp);

    return temp;
}

int main(void) {
    double temp;
    int i;
    time_t start_time, end_time;
    double elapsed_time;

    printf("Starting temperature monitor...\n");
    printf("Press Ctrl+C to exit.\n");

    start_time = time(NULL);

    for (i = 0; i < NUM_SAMPLES; i++) {
        temp = get_temperature();
        printf("Sample %d: %.2f°C\n", i+1, temp);
        sleep(5);
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    printf("\nTemperature monitoring completed in %.2f seconds.\n", elapsed_time);

    return 0;
}