//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <time.h>

#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 4
#define YELLOW_LIGHT_DURATION 2
#define LIGHT_CYCLE_COUNT 10

enum LightState {
    RED,
    GREEN,
    YELLOW
};

void illuminate(enum LightState state) {
    switch (state) {
        case RED:
            printf("\033[1;31mThe crimson sun casts its shadow on the road,\n");
            printf("As the world halts, a dancer in stillness.\n");
            break;
        case GREEN:
            printf("\033[1;32mIn the emerald glow of life granting passage,\n");
            printf("The universe spins, cars drift like thoughts in a breeze.\n");
            break;
        case YELLOW:
            printf("\033[1;33mA flicker of gold whispers caution,\n");
            printf("As the moment hangs, a breath before the rush.\n");
            break;
    }
    // Reset color after printing
    printf("\033[0m");
}

void traffic_light_controller() {
    for (int cycle = 0; cycle < LIGHT_CYCLE_COUNT; cycle++) {
        illuminate(RED);
        sleep(RED_LIGHT_DURATION);
        
        illuminate(GREEN);
        sleep(GREEN_LIGHT_DURATION);
        
        illuminate(YELLOW);
        sleep(YELLOW_LIGHT_DURATION);
    }
    
    printf("\nTranscendence achieved! The cycle has danced its last step.\n");
}

int main() {
    printf("\033[1;34mWelcome to the Traffic Light Theater,\n");
    printf("Where colors breathe and shadows twirl.\n");
    printf("Each light a story, each pause a verse.\033[0m\n");
    
    traffic_light_controller();

    printf("\033[1;35mThe curtains draw, the audience fades,\n");
    printf("In this surreal play of light and time.\033[0m\n");
    
    return 0;
}