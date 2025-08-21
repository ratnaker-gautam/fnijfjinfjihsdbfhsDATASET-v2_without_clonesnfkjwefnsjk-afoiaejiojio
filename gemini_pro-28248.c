//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Traffic light states */
typedef enum {
    RED,
    YELLOW,
    GREEN,
    OFF
} traffic_light_state;

/* Traffic light controller */
typedef struct {
    traffic_light_state state;
    uint8_t time_remaining;
    bool pedestrian_button_pressed;
} traffic_light_controller;

/* Initialize the traffic light controller */
void traffic_light_init(traffic_light_controller *controller)
{
    controller->state = RED;
    controller->time_remaining = 100;
    controller->pedestrian_button_pressed = false;
}

/* Update the traffic light controller */
void traffic_light_update(traffic_light_controller *controller)
{
    if (controller->time_remaining == 0) {
        switch (controller->state) {
            case RED:
                if (controller->pedestrian_button_pressed) {
                    controller->state = YELLOW;
                    controller->time_remaining = 5;
                } else {
                    controller->state = GREEN;
                    controller->time_remaining = 100;
                }
                break;
            case YELLOW:
                controller->state = RED;
                controller->time_remaining = 100;
                break;
            case GREEN:
                controller->state = YELLOW;
                controller->time_remaining = 5;
                break;
            case OFF:
                break;
        }
    }

    controller->time_remaining--;
}

/* Get the traffic light state */
traffic_light_state traffic_light_get_state(traffic_light_controller *controller)
{
    return controller->state;
}

/* Set the pedestrian button pressed state */
void traffic_light_set_pedestrian_button_pressed(traffic_light_controller *controller, bool pressed)
{
    controller->pedestrian_button_pressed = pressed;
}

/* Main function */
int main(void)
{
    traffic_light_controller controller;

    traffic_light_init(&controller);

    while (true) {
        traffic_light_update(&controller);

        switch (traffic_light_get_state(&controller)) {
            case RED:
                printf("Red light is on\n");
                break;
            case YELLOW:
                printf("Yellow light is on\n");
                break;
            case GREEN:
                printf("Green light is on\n");
                break;
            case OFF:
                printf("Traffic light is off\n");
                break;
        }

        sleep(1);
    }

    return 0;
}