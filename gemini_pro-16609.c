//GEMINI-pro DATASET v1.0 Category: Temperature Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the temperature conversion functions
double convert_to_celsius(double fahrenheit) {
    return (fahrenheit - 32) * 5 / 9;
}

double convert_to_fahrenheit(double celsius) {
    return (celsius * 9 / 5) + 32;
}

// Define the thread function
void *temperature_converter(void *args) {
    // Extract the temperature and conversion type from the arguments
    struct {
        double temperature;
        char conversion_type;
    } *thread_args = (struct {
        double temperature;
        char conversion_type;
    } *)args;

    double converted_temperature;
    
    // Perform the temperature conversion
    switch (thread_args->conversion_type) {
        case 'C':
            converted_temperature = convert_to_celsius(thread_args->temperature);
            break;
        case 'F':
            converted_temperature = convert_to_fahrenheit(thread_args->temperature);
            break;
        default:
            fprintf(stderr, "Invalid conversion type: %c\n", thread_args->conversion_type);
            return NULL;
    }

    // Print the converted temperature
    printf("Converted temperature: %.2f\n", converted_temperature);

    return NULL;
}

int main() {
    // Create an array of temperature conversion tasks
    struct {
        double temperature;
        char conversion_type;
    } tasks[] = {
        {20.0, 'C'},
        {100.0, 'F'},
        {32.0, 'C'},
        {80.0, 'F'},
        {0.0, 'C'},
    };
    
    // Create an array of threads
    pthread_t threads[5];

    // Create the threads and assign them the conversion tasks
    for (int i = 0; i < 5; i++) {
        if (pthread_create(&threads[i], NULL, temperature_converter, &tasks[i]) != 0) {
            fprintf(stderr, "Failed to create thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all the threads to finish
    for (int i = 0; i < 5; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Failed to join thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}