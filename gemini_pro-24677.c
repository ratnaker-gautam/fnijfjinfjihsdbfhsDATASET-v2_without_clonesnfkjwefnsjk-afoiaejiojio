//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

// GPS data structure
typedef struct {
    double lat;
    double lon;
    double alt;
    double speed;
} GPSData;

// Mutex to protect GPS data
pthread_mutex_t GPS_mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to wait for GPS update
pthread_cond_t GPS_cond = PTHREAD_COND_INITIALIZER;

// GPS thread
void *GPS_thread(void *arg) {
    GPSData *GPS_data = arg;

    // Generate GPS data
    while (true) {
        pthread_mutex_lock(&GPS_mutex);

        GPS_data->lat += rand() % 10 / 1000.0;
        GPS_data->lon += rand() % 10 / 1000.0;
        GPS_data->alt += rand() % 10 / 100.0;
        GPS_data->speed += rand() % 10 / 100.0;

        // Signal that GPS data has been updated
        pthread_cond_signal(&GPS_cond);
        pthread_mutex_unlock(&GPS_mutex);

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Main function
int main() {
    // Create GPS data
    GPSData GPS_data = {0.0, 0.0, 0.0, 0.0};

    // Create GPS thread
    pthread_t GPS_thread_id;
    pthread_create(&GPS_thread_id, NULL, GPS_thread, &GPS_data);

    // Main loop
    while (true) {
        pthread_mutex_lock(&GPS_mutex);

        // Wait for GPS update
        pthread_cond_wait(&GPS_cond, &GPS_mutex);

        // Get GPS data
        printf("Lat: %f, Lon: %f, Alt: %f, Speed: %f\n", GPS_data.lat, GPS_data.lon, GPS_data.alt, GPS_data.speed);

        pthread_mutex_unlock(&GPS_mutex);
    }

    // Join GPS thread
    pthread_join(GPS_thread_id, NULL);

    return 0;
}