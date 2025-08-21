//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define NUM_STATIONS 5
#define MAX_OBSERVATIONS 20
#define CITY_NAME_LENGTH 50

typedef struct {
    char city[CITY_NAME_LENGTH];
    float temperature;
    float humidity;
    float windSpeed;
} WeatherData;

typedef struct {
    int station_id;
    WeatherData report[MAX_OBSERVATIONS];
    int observation_count;
    pthread_mutex_t lock;
} WeatherStation;

void* collectWeatherData(void* arg) {
    WeatherStation* station = (WeatherStation*) arg;
    srand(time(0) + station->station_id);
    
    while (station->observation_count < MAX_OBSERVATIONS) {
        pthread_mutex_lock(&station->lock);
        
        // Simulate weather data collection
        WeatherData data;
        snprintf(data.city, CITY_NAME_LENGTH, "City_%d", station->station_id);
        data.temperature = (float)(rand() % 301 - 100) / 10; // Range: -10.0 to +30.0
        data.humidity = (float)(rand() % 101); // Range: 0 to 100%
        data.windSpeed = (float)(rand() % 151) / 10; // Range: 0 to 15.0
        
        station->report[station->observation_count++] = data;
        printf("Station %d: Collected data - %s: Temp: %.1f C, Humidity: %.1f%%, Wind Speed: %.1f m/s\n",
               station->station_id, data.city, data.temperature, data.humidity, data.windSpeed);
        
        pthread_mutex_unlock(&station->lock);
        sleep(rand() % 3); // Simulate delay between data collections
    }
    
    return NULL;
}

void* generateWeatherReport(void* arg) {
    WeatherStation* station = (WeatherStation*) arg;
    
    while (station->observation_count < MAX_OBSERVATIONS) {
        sleep(5); // Generate report every 5 seconds
        pthread_mutex_lock(&station->lock);
        
        if (station->observation_count > 0) {
            printf("Station %d: Generating report...\n", station->station_id);
            for (int i = 0; i < station->observation_count; i++) {
                WeatherData data = station->report[i];
                printf(" Station %d Report - %s: Temp: %.1f C, Humidity: %.1f%%, Wind Speed: %.1f m/s\n",
                       station->station_id, data.city, data.temperature, data.humidity, data.windSpeed);
            }
        }
        
        pthread_mutex_unlock(&station->lock);
    }
    
    return NULL;
}

int main() {
    pthread_t collectors[NUM_STATIONS];
    pthread_t reporters[NUM_STATIONS];
    WeatherStation stations[NUM_STATIONS];
    
    for (int i = 0; i < NUM_STATIONS; i++) {
        stations[i].station_id = i;
        stations[i].observation_count = 0;
        pthread_mutex_init(&stations[i].lock, NULL);
        
        pthread_create(&collectors[i], NULL, collectWeatherData, (void*)&stations[i]);
        pthread_create(&reporters[i], NULL, generateWeatherReport, (void*)&stations[i]);
    }
    
    for (int i = 0; i < NUM_STATIONS; i++) {
        pthread_join(collectors[i], NULL);
        pthread_join(reporters[i], NULL);
        pthread_mutex_destroy(&stations[i].lock);
    }
    
    printf("All weather data collection is finished.\n");
    return 0;
}