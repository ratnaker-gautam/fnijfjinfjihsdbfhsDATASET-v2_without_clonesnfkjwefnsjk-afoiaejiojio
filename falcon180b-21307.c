//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMPERATURES 1000
#define SECONDS_PER_MINUTE 60
#define MINUTES_PER_HOUR 60
#define HOURS_PER_DAY 24
#define DAYS_PER_WEEK 7

struct Temperature {
    double value;
    time_t timestamp;
};

void add_temperature(struct Temperature *temperatures, int *count, double new_temp) {
    if (*count >= MAX_TEMPERATURES) {
        fprintf(stderr, "Error: Maximum number of temperatures reached.\n");
        exit(1);
    }

    temperatures[*count].value = new_temp;
    temperatures[*count].timestamp = time(NULL);
    (*count)++;
}

void print_average_temperature(struct Temperature *temperatures, int count, double *average) {
    double sum = 0;

    for (int i = 0; i < count; i++) {
        sum += temperatures[i].value;
    }

    *average = sum / count;

    printf("Average temperature: %.2f\n", *average);
}

void print_temperatures(struct Temperature *temperatures, int count) {
    printf("Temperatures:\n");

    for (int i = 0; i < count; i++) {
        printf("%.2f @ ", temperatures[i].value);
        printf("%s", ctime(&temperatures[i].timestamp));
    }
}

int main() {
    struct Temperature temperatures[MAX_TEMPERATURES];
    int temperature_count = 0;

    double average_temperature;

    add_temperature(temperatures, &temperature_count, 20.5);
    add_temperature(temperatures, &temperature_count, 21.0);
    add_temperature(temperatures, &temperature_count, 22.5);

    print_temperatures(temperatures, temperature_count);

    print_average_temperature(temperatures, temperature_count, &average_temperature);

    return 0;
}