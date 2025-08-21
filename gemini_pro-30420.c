//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP 100.0
#define MIN_TEMP -50.0
#define TEMP_PRECISION 0.1

#define MAX_TIME 600.0
#define MIN_TIME 0.0
#define TIME_PRECISION 1.0

#define MAX_STEPS 1000
#define MIN_STEPS 10
#define STEPS_PRECISION 10

#define MAX_ERROR 1.0
#define MIN_ERROR 0.0
#define ERROR_PRECISION 0.1

typedef struct {
    double temp;
    double time;
    double steps;
    double error;
} Measurement;

int main() {
    Measurement m;
    FILE *fp;
    char line[1024];
    int i = 0;

    fp = fopen("temperature.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }

    while (fgets(line, 1024, fp) != NULL) {
        if (i == 0) {
            m.temp = atof(line);
        } else if (i == 1) {
            m.time = atof(line);
        } else if (i == 2) {
            m.steps = atof(line);
        } else if (i == 3) {
            m.error = atof(line);
        }
        i++;
    }

    fclose(fp);

    printf("Temperature: %.1f\n", m.temp);
    printf("Time: %.1f\n", m.time);
    printf("Steps: %.1f\n", m.steps);
    printf("Error: %.1f\n", m.error);

    return EXIT_SUCCESS;
}