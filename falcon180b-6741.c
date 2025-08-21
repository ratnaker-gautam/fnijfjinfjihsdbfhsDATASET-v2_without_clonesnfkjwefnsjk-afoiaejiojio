//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Function to convert Celsius to Fahrenheit
void celsius_to_fahrenheit(double celsius) {
    double fahrenheit = (celsius * 9.0 / 5.0) + 32.0;
    printf("%.2f Celsius is equal to %.2f Fahrenheit.\n", celsius, fahrenheit);
}

// Function to convert Fahrenheit to Celsius
void fahrenheit_to_celsius(double fahrenheit) {
    double celsius = (fahrenheit - 32.0) * 5.0 / 9.0;
    printf("%.2f Fahrenheit is equal to %.2f Celsius.\n", fahrenheit, celsius);
}

void *thread_func(void *arg) {
    double temperature = *(double *) arg;
    if (temperature < -273.15) {
        printf("Invalid temperature.\n");
        return NULL;
    }

    int choice = rand() % 2; // Randomly choose Celsius or Fahrenheit

    if (choice == 0) {
        celsius_to_fahrenheit(temperature);
    } else {
        fahrenheit_to_celsius(temperature);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    double temperatures[NUM_THREADS] = {0.0, 25.0, -40.0, 100.0, -200.0};

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &temperatures[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}