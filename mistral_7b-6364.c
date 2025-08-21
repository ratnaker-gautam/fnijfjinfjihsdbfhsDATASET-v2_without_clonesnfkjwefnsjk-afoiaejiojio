//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI M_PI

// Structure to hold GPS data
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    double timestamp;
} gps_data_t;

// Function to generate random GPS data
gps_data_t generate_random_gps_data() {
    gps_data_t data;

    data.latitude = 37.7749 + 0.005 * rand() / (double)RAND_MAX;
    data.longitude = -122.4194 + 0.005 * rand() / (double)RAND_MAX;
    data.altitude = 10.0 + 50.0 * rand() / (double)RAND_MAX;
    data.speed = 10.0 + 50.0 * rand() / (double)RAND_MAX;
    data.heading = 0.0 + 360.0 * rand() / (double)RAND_MAX;
    data.timestamp = time(NULL) + 3600.0 * rand() / (double)RAND_MAX;

    return data;
}

// Function to simulate GPS navigation
void simulate_gps_navigation(int num_steps) {
    gps_data_t current_position;
    gps_data_t previous_position;
    double distance_traveled = 0.0;
    double average_speed = 0.0;
    double standard_deviation_speed = 0.0;

    for (int i = 0; i < num_steps; i++) {
        current_position = generate_random_gps_data();
        printf("Step %d: Latitude=%.6f, Longitude=%.6f, Altitude=%.1f, Speed=%.1f km/h, Heading=%.1f degrees, Timestamp=%s\n", i, current_position.latitude, current_position.longitude, current_position.altitude, current_position.speed, current_position.heading, ctime(&current_position.timestamp));

        if (i > 0) {
            double distance = sqrt(pow(current_position.latitude - previous_position.latitude, 2) + pow(current_position.longitude - previous_position.longitude, 2));
            distance_traveled += distance;
            average_speed += current_position.speed;
        }

        previous_position = current_position;
    }

    average_speed /= num_steps;
    standard_deviation_speed = sqrt(pow(average_speed, 2) / num_steps - pow(standard_deviation_speed, 2));

    printf("Total Distance Traveled: %.2f km\n", distance_traveled);
    printf("Average Speed: %.1f km/h\n", average_speed);
    printf("Standard Deviation of Speed: %.1f km/h\n", standard_deviation_speed);
}

int main() {
    srand(time(NULL));
    int num_steps = 10;

    simulate_gps_navigation(num_steps);

    return 0;
}