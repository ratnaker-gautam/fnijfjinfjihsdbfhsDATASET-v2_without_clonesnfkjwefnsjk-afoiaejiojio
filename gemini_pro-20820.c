//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
/*
 * Ada Lovelace Traffic Light Controller
 */

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

/*
 * Constants
 */

#define N_LIGHTS 3
#define N_STATES 8
#define STATE_RED 0
#define STATE_YELLOW 1
#define STATE_GREEN 2
#define STATE_OFF 3
#define STATE_RED_YELLOW 4
#define STATE_YELLOW_GREEN 5
#define STATE_GREEN_RED 6
#define STATE_YELLOW_OFF 7

/*
 * Global variables
 */

int lights[N_LIGHTS];
int state = STATE_RED;

/*
 * Functions
 */

void init_lights()
{
    for (int i = 0; i < N_LIGHTS; i++) {
        lights[i] = STATE_OFF;
    }
}

void set_light(int light, int state)
{
    lights[light] = state;
}

void update_state()
{
    switch (state) {
        case STATE_RED:
            state = STATE_RED_YELLOW;
            break;
        case STATE_RED_YELLOW:
            state = STATE_GREEN;
            break;
        case STATE_GREEN:
            state = STATE_YELLOW_GREEN;
            break;
        case STATE_YELLOW_GREEN:
            state = STATE_YELLOW;
            break;
        case STATE_YELLOW:
            state = STATE_RED;
            break;
        case STATE_YELLOW_OFF:
            state = STATE_OFF;
            break;
        default:
            break;
    }
}

void display_lights()
{
    printf("\n");
    for (int i = 0; i < N_LIGHTS; i++) {
        switch (lights[i]) {
            case STATE_RED:
                printf("RED   ");
                break;
            case STATE_YELLOW:
                printf("YELLOW");
                break;
            case STATE_GREEN:
                printf("GREEN ");
                break;
            case STATE_OFF:
                printf("OFF   ");
                break;
            default:
                break;
        }
    }
    printf("\n\n");
}

int main(int argc, char *argv[])
{
    init_lights();

    while (1) {
        update_state();
        display_lights();
        sleep(1);
    }

    return 0;
}