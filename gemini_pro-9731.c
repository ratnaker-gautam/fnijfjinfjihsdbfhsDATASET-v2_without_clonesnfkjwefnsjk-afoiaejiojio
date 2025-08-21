//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

typedef struct {
    float temperature;
    uint32_t timestamp;
} TemperatureSample;

typedef struct {
    TemperatureSample *samples;
    size_t length;
    size_t capacity;
} TemperatureBuffer;

TemperatureBuffer *temperature_buffer_create(size_t capacity) {
    TemperatureBuffer *buffer = malloc(sizeof(TemperatureBuffer));
    if (buffer == NULL) {
        return NULL;
    }

    buffer->capacity = capacity;
    buffer->length = 0;
    buffer->samples = malloc(sizeof(TemperatureSample) * capacity);
    if (buffer->samples == NULL) {
        free(buffer);
        return NULL;
    }

    return buffer;
}

void temperature_buffer_destroy(TemperatureBuffer *buffer) {
    free(buffer->samples);
    free(buffer);
}

bool temperature_buffer_add(TemperatureBuffer *buffer, float temperature, uint32_t timestamp) {
    if (buffer->length == buffer->capacity) {
        return false;
    }

    buffer->samples[buffer->length].temperature = temperature;
    buffer->samples[buffer->length].timestamp = timestamp;
    buffer->length++;

    return true;
}

float temperature_buffer_get_average(TemperatureBuffer *buffer) {
    if (buffer->length == 0) {
        return NAN;
    }

    float sum = 0.0;
    for (size_t i = 0; i < buffer->length; i++) {
        sum += buffer->samples[i].temperature;
    }

    return sum / buffer->length;
}

float temperature_buffer_get_max(TemperatureBuffer *buffer) {
    if (buffer->length == 0) {
        return NAN;
    }

    float max = buffer->samples[0].temperature;
    for (size_t i = 1; i < buffer->length; i++) {
        if (buffer->samples[i].temperature > max) {
            max = buffer->samples[i].temperature;
        }
    }

    return max;
}

float temperature_buffer_get_min(TemperatureBuffer *buffer) {
    if (buffer->length == 0) {
        return NAN;
    }

    float min = buffer->samples[0].temperature;
    for (size_t i = 1; i < buffer->length; i++) {
        if (buffer->samples[i].temperature < min) {
            min = buffer->samples[i].temperature;
        }
    }

    return min;
}

double temperature_buffer_get_standard_deviation(TemperatureBuffer *buffer) {
    if (buffer->length == 0) {
        return NAN;
    }

    float average = temperature_buffer_get_average(buffer);

    double sum_of_squared_differences = 0.0;
    for (size_t i = 0; i < buffer->length; i++) {
        double difference = buffer->samples[i].temperature - average;
        sum_of_squared_differences += difference * difference;
    }

    double variance = sum_of_squared_differences / (buffer->length - 1);
    return sqrt(variance);
}

int main() {
    TemperatureBuffer *buffer = temperature_buffer_create(100);
    if (buffer == NULL) {
        fprintf(stderr, "Error creating temperature buffer\n");
        return EXIT_FAILURE;
    }

    // Add some sample data to the buffer
    for (uint32_t timestamp = 0; timestamp < 100; timestamp++) {
        float temperature = 20.0 + rand() % 10;
        temperature_buffer_add(buffer, temperature, timestamp);
    }

    // Print some statistics about the temperature data
    printf("Average temperature: %.2f\n", temperature_buffer_get_average(buffer));
    printf("Maximum temperature: %.2f\n", temperature_buffer_get_max(buffer));
    printf("Minimum temperature: %.2f\n", temperature_buffer_get_min(buffer));
    printf("Standard deviation: %.2f\n", temperature_buffer_get_standard_deviation(buffer));

    // Destroy the buffer
    temperature_buffer_destroy(buffer);

    return EXIT_SUCCESS;
}