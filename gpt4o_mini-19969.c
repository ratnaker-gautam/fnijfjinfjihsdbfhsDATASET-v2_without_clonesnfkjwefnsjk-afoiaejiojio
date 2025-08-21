//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration; // duration in seconds
} TrafficLight;

void displayLight(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("\n\t   *  *  *  *  *\n");
            printf("\t   *      RED     *\n");
            printf("\t   *  *  *  *  *\n");
            break;
        case YELLOW:
            printf("\n\t   *  *  *  *  *\n");
            printf("\t   *   YELLOW    *\n");
            printf("\t   *  *  *  *  *\n");
            break;
        case GREEN:
            printf("\n\t   *  *  *  *  *\n");
            printf("\t   *   GREEN     *\n");
            printf("\t   *  *  *  *  *\n");
            break;
    }
}

void changeLight(TrafficLight* light) {
    if (light->state == RED) {
        light->state = GREEN;
        light->duration = 10; // Green lasts for 10 seconds
    } else if (light->state == GREEN) {
        light->state = YELLOW;
        light->duration = 3; // Yellow lasts for 3 seconds
    } else if (light->state == YELLOW) {
        light->state = RED;
        light->duration = 10; // Red lasts for 10 seconds
    }
}

void printMessage(const char* character, const char* message) {
    printf("%s: %s\n", character, message);
}

int main() {
    TrafficLight light;
    light.state = RED;
    light.duration = 10;

    const char* romeo = "Romeo";
    const char* juliet = "Juliet";

    while (1) {
        displayLight(light);
        printMessage(romeo, "O, how I long for the green light of love!");
        printMessage(juliet, "Fear not, dear Romeo, this light shall soon be yours!");

        for (int i = 0; i < light.duration; i++) {
            if (i == light.duration - 1) {
                changeLight(&light);
            }
            sleep(1);
        }

        if (light.state == GREEN) {
            printMessage(romeo, "Ah, the thrill of freedom and swift passage!");
            printMessage(juliet, "But wary I am of the fleeting moments...");
        } else if (light.state == YELLOW) {
            printMessage(romeo, "Haste thee, dear Julie, before the red once more descends!");
            printMessage(juliet, "Aye, time doth flow as a river, swift yet cautious.");
        } else if (light.state == RED) {
            printMessage(romeo, "Alas! We are halted in our paths, love's journey paused.");
            printMessage(juliet, "Patience sweet Romeo, for love shall find its way.");
        }
    }

    return 0;
}