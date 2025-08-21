//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

typedef struct _Gps Gps;
struct _Gps {
    double latitude;
    double longitude;
    double speed;
    double heading;
    bool is_valid;

    void (*update)(Gps* self, double latitude, double longitude, double speed, double heading);
};

void gps_init(Gps* self, void (*update)(Gps* self, double latitude, double longitude, double speed, double heading)) {
    self->latitude = 0.0;
    self->longitude = 0.0;
    self->speed = 0.0;
    self->heading = 0.0;
    self->is_valid = false;

    self->update = update;
}

void gps_update(Gps* self, double latitude, double longitude, double speed, double heading) {
    self->latitude = latitude;
    self->longitude = longitude;
    self->speed = speed;
    self->heading = heading;

    self->is_valid = true;

    if (self->update != NULL) {
        self->update(self, latitude, longitude, speed, heading);
    }
}

void gps_display(Gps* self) {
    if (!self->is_valid) {
        printf("Invalid GPS data\n");
        return;
    }

    printf("Latitude: %.6f\n", self->latitude);
    printf("Longitude: %.6f\n", self->longitude);
    printf("Speed: %.1f km/h\n", self->speed * 3.6);
    printf("Heading: %.1f degrees\n", self->heading);
}

int main() {
    Gps gps;
    gps_init(&gps, NULL);

    int num_updates = 10;
    for (int i = 0; i < num_updates; i++) {
        double latitude = (double) (i / 10.0) * 0.01 - 0.05;
        double longitude = (double) (i % 10) / 10.0 + 0.02;
        double speed = 5.0 + (double) rand() / RAND_MAX * 10.0;
        double heading = (double) rand() / RAND_MAX * 360.0;

        gps_update(&gps, latitude, longitude, speed, heading);
        gps_display(&gps);
    }

    return 0;
}