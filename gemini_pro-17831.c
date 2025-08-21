//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

// Assuming temperature sensor provides readings between 0 and 100 degrees Celsius

#define TEMP_THRESHOLD 90

typedef struct {
    float temperature;
    bool alert;
} TemperatureData;

pthread_mutex_t temperature_mutex;
pthread_cond_t temperature_cond;

void *temperature_monitor_thread(void *arg)
{
    TemperatureData *data = (TemperatureData *)arg;

    while (true)
    {
        // Simulate temperature readings
        data->temperature = (float)rand() / RAND_MAX * 100;

        pthread_mutex_lock(&temperature_mutex);
        if (data->temperature >= TEMP_THRESHOLD)
        {
            data->alert = true;
            pthread_cond_signal(&temperature_cond);
        }
        pthread_mutex_unlock(&temperature_mutex);

        // Sleep for a random interval between 1 and 5 seconds
        sleep(1 + (rand() % 5));
    }

    return NULL;
}

void *temperature_alert_thread(void *arg)
{
    TemperatureData *data = (TemperatureData *)arg;

    while (true)
    {
        pthread_mutex_lock(&temperature_mutex);
        while (!data->alert)
        {
            pthread_cond_wait(&temperature_cond, &temperature_mutex);
        }
        pthread_mutex_unlock(&temperature_mutex);

        // Trigger the alert mechanism
        printf("Temperature alert: %.1f degrees Celsius\n", data->temperature);
        data->alert = false;
    }

    return NULL;
}

int main()
{
    srand(time(NULL));

    TemperatureData data = {0.0, false};

    pthread_mutex_init(&temperature_mutex, NULL);
    pthread_cond_init(&temperature_cond, NULL);

    pthread_t monitor_thread, alert_thread;

    pthread_create(&monitor_thread, NULL, temperature_monitor_thread, &data);
    pthread_create(&alert_thread, NULL, temperature_alert_thread, &data);

    pthread_join(monitor_thread, NULL);
    pthread_join(alert_thread, NULL);

    pthread_mutex_destroy(&temperature_mutex);
    pthread_cond_destroy(&temperature_cond);

    return 0;
}