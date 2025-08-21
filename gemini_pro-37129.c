//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_INTERSECTIONS 4
#define NUM_LANES_PER_INTERSECTION 4
#define NUM_SENSORS_PER_LANE 2
#define NUM_TRAFFIC_LIGHTS_PER_INTERSECTION 4

typedef struct {
    int intersection_id;
    int lane_id;
    int sensor_id;
    int num_cars;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} sensor_t;

typedef struct {
    int intersection_id;
    int traffic_light_id;
    int state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} traffic_light_t;

sensor_t sensors[NUM_INTERSECTIONS][NUM_LANES_PER_INTERSECTION][NUM_SENSORS_PER_LANE];
traffic_light_t traffic_lights[NUM_INTERSECTIONS][NUM_TRAFFIC_LIGHTS_PER_INTERSECTION];
pthread_t sensor_threads[NUM_INTERSECTIONS][NUM_LANES_PER_INTERSECTION][NUM_SENSORS_PER_LANE];
pthread_t traffic_light_threads[NUM_INTERSECTIONS][NUM_TRAFFIC_LIGHTS_PER_INTERSECTION];

void *sensor_thread(void *arg) {
    sensor_t *sensor = (sensor_t *)arg;

    while (1) {
        // Wait for a car to be detected
        pthread_mutex_lock(&sensor->mutex);
        while (sensor->num_cars == 0) {
            pthread_cond_wait(&sensor->cond, &sensor->mutex);
        }
        pthread_mutex_unlock(&sensor->mutex);

        // Increment the number of cars detected
        pthread_mutex_lock(&sensor->mutex);
        sensor->num_cars++;
        pthread_mutex_unlock(&sensor->mutex);

        // Signal the traffic light that a car has been detected
        traffic_light_t *traffic_light = &traffic_lights[sensor->intersection_id][sensor->lane_id];
        pthread_mutex_lock(&traffic_light->mutex);
        traffic_light->state = 1;
        pthread_cond_signal(&traffic_light->cond);
        pthread_mutex_unlock(&traffic_light->mutex);
    }
}

void *traffic_light_thread(void *arg) {
    traffic_light_t *traffic_light = (traffic_light_t *)arg;

    while (1) {
        // Wait for a car to be detected
        pthread_mutex_lock(&traffic_light->mutex);
        while (traffic_light->state == 0) {
            pthread_cond_wait(&traffic_light->cond, &traffic_light->mutex);
        }
        pthread_mutex_unlock(&traffic_light->mutex);

        // Change the traffic light to green
        pthread_mutex_lock(&traffic_light->mutex);
        traffic_light->state = 2;
        pthread_mutex_unlock(&traffic_light->mutex);

        // Wait for a car to pass through the intersection
        sleep(1);

        // Change the traffic light to red
        pthread_mutex_lock(&traffic_light->mutex);
        traffic_light->state = 0;
        pthread_mutex_unlock(&traffic_light->mutex);
    }
}

int main() {
    // Initialize the sensors
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        for (int j = 0; j < NUM_LANES_PER_INTERSECTION; j++) {
            for (int k = 0; k < NUM_SENSORS_PER_LANE; k++) {
                sensor_t *sensor = &sensors[i][j][k];
                sensor->intersection_id = i;
                sensor->lane_id = j;
                sensor->sensor_id = k;
                sensor->num_cars = 0;
                pthread_mutex_init(&sensor->mutex, NULL);
                pthread_cond_init(&sensor->cond, NULL);
            }
        }
    }

    // Initialize the traffic lights
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        for (int j = 0; j < NUM_TRAFFIC_LIGHTS_PER_INTERSECTION; j++) {
            traffic_light_t *traffic_light = &traffic_lights[i][j];
            traffic_light->intersection_id = i;
            traffic_light->traffic_light_id = j;
            traffic_light->state = 0;
            pthread_mutex_init(&traffic_light->mutex, NULL);
            pthread_cond_init(&traffic_light->cond, NULL);
        }
    }

    // Create the sensor threads
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        for (int j = 0; j < NUM_LANES_PER_INTERSECTION; j++) {
            for (int k = 0; k < NUM_SENSORS_PER_LANE; k++) {
                pthread_create(&sensor_threads[i][j][k], NULL, sensor_thread, &sensors[i][j][k]);
            }
        }
    }

    // Create the traffic light threads
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        for (int j = 0; j < NUM_TRAFFIC_LIGHTS_PER_INTERSECTION; j++) {
            pthread_create(&traffic_light_threads[i][j], NULL, traffic_light_thread, &traffic_lights[i][j]);
        }
    }

    while (1) {
        // Wait for a car to be detected
        sleep(1);
    }

    return 0;
}