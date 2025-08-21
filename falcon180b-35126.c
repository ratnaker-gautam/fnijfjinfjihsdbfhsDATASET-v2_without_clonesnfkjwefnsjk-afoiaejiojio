//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_GPS_POINTS 100

struct gps_point {
    double latitude;
    double longitude;
    int timestamp;
};

struct gps_data {
    struct gps_point gps_points[MAX_GPS_POINTS];
    int num_gps_points;
    int next_index;
};

pthread_mutex_t gps_mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    struct gps_data *gps_data = arg;
    int i;

    for (i = 0; i < 10; i++) {
        pthread_mutex_lock(&gps_mutex);
        if (gps_data->num_gps_points < MAX_GPS_POINTS) {
            gps_data->gps_points[gps_data->num_gps_points].latitude = rand() % 100;
            gps_data->gps_points[gps_data->num_gps_points].longitude = rand() % 100;
            gps_data->gps_points[gps_data->num_gps_points].timestamp = time(NULL);
            gps_data->num_gps_points++;
        }
        pthread_mutex_unlock(&gps_mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    struct gps_data gps_data;

    gps_data.num_gps_points = 0;
    gps_data.next_index = 0;

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &gps_data);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total GPS points collected: %d\n", gps_data.num_gps_points);

    return 0;
}