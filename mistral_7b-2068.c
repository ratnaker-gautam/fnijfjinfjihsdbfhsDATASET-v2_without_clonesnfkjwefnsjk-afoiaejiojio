//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
    double speed;
    double heading;
} gps_data_t;

void update_gps(gps_data_t *gps, double new_latitude, double new_longitude, double new_speed, double new_heading) {
    gps->latitude = new_latitude;
    gps->longitude = new_longitude;
    gps->speed = new_speed;
    gps->heading = new_heading;
}

void calculate_heading(gps_data_t *prev_gps, gps_data_t *current_gps, double *heading) {
    double delta_longitude = current_gps->longitude - prev_gps->longitude;
    double y = sin(delta_longitude * PI / 180.0);
    double x = cos(prev_gps->heading * PI / 180.0) * cos(current_gps->heading * PI / 180.0) + sin(prev_gps->heading * PI / 180.0) * sin(current_gps->heading * PI / 180.0) * cos(PI / 2.0);
    *heading = atan2(y, x) * 180.0 / PI;
}

int main() {
    gps_data_t gps;
    gps_data_t prev_gps;
    double heading;

    update_gps(&gps, 40.7128, -74.0060, 0.0, 0.0);

    for (int i = 1; i < 6; i++) {
        double new_latitude = 40.7128 + (0.001 * i);
        double new_longitude = -74.0060 + (0.001 * i);

        gps_data_t temp_gps;
        update_gps(&temp_gps, new_latitude, new_longitude, sqrt(pow(0.001, 2.0) + pow(0.001, 2.0)), 0.0);

        if (i > 0) {
            calculate_heading(&gps, &temp_gps, &heading);
            printf("Position: (%lf, %lf)\n", temp_gps.latitude, temp_gps.longitude);
            printf("Speed: %lf\n", temp_gps.speed);
            printf("Heading: %lf degrees\n", heading);
            prev_gps = gps;
            gps = temp_gps;
        }
    }

    return 0;
}