//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 4

int celsius_to_fahrenheit(int celsius) {
    return (int)round((celsius * 1.8) + 32);
}

int fahrenheit_to_celsius(int fahrenheit) {
    return (int)round((fahrenheit - 32) / 1.8);
}

void *celsius_thread(void *arg) {
    int celsius = (int)arg;
    int fahrenheit = celsius_to_fahrenheit(celsius);
    printf("%.2f Celsius = %.2f Fahrenheit\n", celsius, fahrenheit);
    return NULL;
}

void *fahrenheit_thread(void *arg) {
    int fahrenheit = (int)arg;
    int celsius = fahrenheit_to_celsius(fahrenheit);
    printf("%.2f Fahrenheit = %.2f Celsius\n", fahrenheit, celsius);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int temperatures[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        temperatures[i] = rand() % 100;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        if (temperatures[i] >= 32 && temperatures[i] <= 212) {
            pthread_create(&threads[i], NULL, fahrenheit_thread, (void *)temperatures[i]);
        } else {
            pthread_create(&threads[i], NULL, celsius_thread, (void *)temperatures[i]);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}