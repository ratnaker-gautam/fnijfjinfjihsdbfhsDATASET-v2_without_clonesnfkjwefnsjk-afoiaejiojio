//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define PEDESTRIAN_CROSSING 4
#define EMERGENCY_VEHICLE 5
#define TRAFFIC_JAMMED 6

struct traffic_light_state {
    int current_state;
    int next_state;
    int timer;
};

void initialize_traffic_light(struct traffic_light_state *state) {
    state->current_state = RED_LIGHT;
    state->next_state = GREEN_LIGHT;
    state->timer = 0;
}

void update_traffic_light(struct traffic_light_state *state) {
    if (state->timer <= 0) {
        state->current_state = state->next_state;
        state->timer = 5;
    } else {
        state->timer--;
    }
}

void handle_emergency_vehicle(struct traffic_light_state *state) {
    if (state->current_state == RED_LIGHT) {
        state->next_state = EMERGENCY_VEHICLE;
    } else if (state->current_state == GREEN_LIGHT) {
        state->next_state = YELLOW_LIGHT;
    }
}

void handle_traffic_jam(struct traffic_light_state *state) {
    if (state->current_state == RED_LIGHT) {
        state->next_state = TRAFFIC_JAMMED;
    } else if (state->current_state == GREEN_LIGHT) {
        state->next_state = YELLOW_LIGHT;
    }
}

void handle_pedestrian_crossing(struct traffic_light_state *state) {
    if (state->current_state == GREEN_LIGHT) {
        state->next_state = PEDESTRIAN_CROSSING;
    }
}

int main() {
    struct traffic_light_state state;
    initialize_traffic_light(&state);

    while (1) {
        update_traffic_light(&state);

        if (state.current_state == RED_LIGHT) {
            printf("Traffic light is red\n");
        } else if (state.current_state == YELLOW_LIGHT) {
            printf("Traffic light is yellow\n");
        } else if (state.current_state == GREEN_LIGHT) {
            printf("Traffic light is green\n");
        }

        if (state.current_state == EMERGENCY_VEHICLE) {
            printf("Emergency vehicle passing\n");
        } else if (state.current_state == PEDESTRIAN_CROSSING) {
            printf("Pedestrians crossing\n");
        } else if (state.current_state == TRAFFIC_JAMMED) {
            printf("Traffic jam\n");
        }

        sleep(1);
    }

    return 0;
}