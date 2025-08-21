//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Thread function to convert Celsius to Fahrenheit
void *celsius_to_fahrenheit(void *arg) {
    double celsius = *(double *)arg;
    double fahrenheit = (celsius * 9 / 5) + 32;
    printf("Celsius: %.2f, Fahrenheit: %.2f\n", celsius, fahrenheit);
    return NULL;
}

// Thread function to convert Fahrenheit to Celsius
void *fahrenheit_to_celsius(void *arg) {
    double fahrenheit = *(double *)arg;
    double celsius = (fahrenheit - 32) * 5 / 9;
    printf("Fahrenheit: %.2f, Celsius: %.2f\n", fahrenheit, celsius);
    return NULL;
}

int main() {
    // Array of temperatures in Celsius
    double temperatures_celsius[] = {0.0, 10.0, 20.0, 30.0, 40.0, 50.0};
    int num_temperatures = sizeof(temperatures_celsius) / sizeof(double);

    // Array of temperatures in Fahrenheit
    double temperatures_fahrenheit[] = {32.0, 50.0, 68.0, 86.0, 104.0, 122.0};
    int num_fahrenheit = sizeof(temperatures_fahrenheit) / sizeof(double);

    // Create threads to convert Celsius to Fahrenheit
    pthread_t threads_celsius[num_temperatures];
    for (int i = 0; i < num_temperatures; i++) {
        pthread_create(&threads_celsius[i], NULL, celsius_to_fahrenheit, &temperatures_celsius[i]);
    }

    // Create threads to convert Fahrenheit to Celsius
    pthread_t threads_fahrenheit[num_fahrenheit];
    for (int i = 0; i < num_fahrenheit; i++) {
        pthread_create(&threads_fahrenheit[i], NULL, fahrenheit_to_celsius, &temperatures_fahrenheit[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_temperatures; i++) {
        pthread_join(threads_celsius[i], NULL);
    }
    for (int i = 0; i < num_fahrenheit; i++) {
        pthread_join(threads_fahrenheit[i], NULL);
    }

    return 0;
}