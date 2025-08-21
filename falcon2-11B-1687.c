//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>
#include <fcntl.h>
#include <sys/stat.h>

#define DEGREE_TO_RADIAN (M_PI / 180)
#define NUM_THREADS 4
#define SECONDS_PER_DAY 24 * 60 * 60
#define MEAN_TEMPERATURE 0
#define MEAN_HUMIDITY 0
#define TEMPERATURE_STD_DEV 0
#define HUMIDITY_STD_DEV 0
#define TEMPERATURE_TOLERANCE 5
#define HUMIDITY_TOLERANCE 20
#define MIN_TEMPERATURE -10
#define MAX_TEMPERATURE 40
#define MIN_HUMIDITY 20
#define MAX_HUMIDITY 80

typedef struct {
    float temperature;
    float humidity;
} WeatherData;

pthread_mutex_t weather_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t humidity_mutex = PTHREAD_MUTEX_INITIALIZER;

void* temperature_thread(void* arg) {
    WeatherData* data = (WeatherData*) arg;
    int i;
    for (i = 0; i < SECONDS_PER_DAY; i++) {
        usleep(100000);
        data->temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE)) + MIN_TEMPERATURE;
        if (data->temperature < MIN_TEMPERATURE || data->temperature > MAX_TEMPERATURE) {
            data->temperature = 0;
        }
        printf("Temperature: %.2f\n", data->temperature);
        pthread_mutex_lock(&weather_mutex);
        printf("Mean temperature: %.2f\n", MEAN_TEMPERATURE);
        printf("Std. dev. temperature: %.2f\n", TEMPERATURE_STD_DEV);
        printf("Tolerance temperature: %.2f\n", TEMPERATURE_TOLERANCE);
        pthread_mutex_unlock(&weather_mutex);
    }
    return NULL;
}

void* humidity_thread(void* arg) {
    WeatherData* data = (WeatherData*) arg;
    int i;
    for (i = 0; i < SECONDS_PER_DAY; i++) {
        usleep(100000);
        data->humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY)) + MIN_HUMIDITY;
        if (data->humidity < MIN_HUMIDITY || data->humidity > MAX_HUMIDITY) {
            data->humidity = 0;
        }
        printf("Humidity: %.2f\n", data->humidity);
        pthread_mutex_lock(&humidity_mutex);
        printf("Mean humidity: %.2f\n", MEAN_HUMIDITY);
        printf("Std. dev. humidity: %.2f\n", HUMIDITY_STD_DEV);
        printf("Tolerance humidity: %.2f\n", HUMIDITY_TOLERANCE);
        pthread_mutex_unlock(&humidity_mutex);
    }
    return NULL;
}

int main() {
    pthread_t thread[NUM_THREADS];
    WeatherData data[NUM_THREADS];
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].temperature = 0;
        data[i].humidity = 0;
        pthread_create(&thread[i], NULL, temperature_thread, &data[i]);
        pthread_create(&thread[i], NULL, humidity_thread, &data[i]);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread[i], NULL);
    }
    return 0;
}