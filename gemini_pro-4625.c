//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
} coordinate;

typedef struct {
    coordinate current_position;
    coordinate destination;
    double speed;
    double bearing;
} gps_state;

void init_gps_state(gps_state *state, double latitude, double longitude, double speed, double bearing) {
    state->current_position.latitude = latitude;
    state->current_position.longitude = longitude;
    state->destination.latitude = latitude;
    state->destination.longitude = longitude;
    state->speed = speed;
    state->bearing = bearing;
}

void update_gps_state(gps_state *state, double time_step) {
    double distance_to_destination = sqrt(pow(state->destination.latitude - state->current_position.latitude, 2) + pow(state->destination.longitude - state->current_position.longitude, 2));
    double time_to_destination = distance_to_destination / state->speed;
    if (time_to_destination > time_step) {
        state->current_position.latitude += (state->destination.latitude - state->current_position.latitude) * time_step / time_to_destination;
        state->current_position.longitude += (state->destination.longitude - state->current_position.longitude) * time_step / time_to_destination;
    } else {
        state->current_position.latitude = state->destination.latitude;
        state->current_position.longitude = state->destination.longitude;
    }
}

void set_destination(gps_state *state, double latitude, double longitude) {
    state->destination.latitude = latitude;
    state->destination.longitude = longitude;
}

void get_current_position(gps_state *state, double *latitude, double *longitude) {
    *latitude = state->current_position.latitude;
    *longitude = state->current_position.longitude;
}

void get_destination(gps_state *state, double *latitude, double *longitude) {
    *latitude = state->destination.latitude;
    *longitude = state->destination.longitude;
}

void get_speed(gps_state *state, double *speed) {
    *speed = state->speed;
}

void get_bearing(gps_state *state, double *bearing) {
    *bearing = state->bearing;
}

int main() {
    gps_state state;
    init_gps_state(&state, 37.785834, -122.406417, 10, 0);
    set_destination(&state, 37.795834, -122.416417);
    double time_step = 1;
    while (1) {
        update_gps_state(&state, time_step);
        double latitude, longitude;
        get_current_position(&state, &latitude, &longitude);
        printf("Current position: (%f, %f)\n", latitude, longitude);
        get_destination(&state, &latitude, &longitude);
        printf("Destination: (%f, %f)\n", latitude, longitude);
        double speed, bearing;
        get_speed(&state, &speed);
        get_bearing(&state, &bearing);
        printf("Speed: %f, Bearing: %f\n", speed, bearing);
        if (fabs(latitude - state.destination.latitude) < 0.0001 && fabs(longitude - state.destination.longitude) < 0.0001) {
            printf("Destination reached!\n");
            break;
        }
    }
    return 0;
}