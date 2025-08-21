//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <unistd.h>
#include <time.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLight;

void displayLight(TrafficLight light) {
    switch (light) {
        case RED:
            printf("🚦 Stop! The light is RED! 🚦\n");
            break;
        case YELLOW:
            printf("🟡 Get Ready! The light is YELLOW! 🟡\n");
            break;
        case GREEN:
            printf("🟢 Go! The light is GREEN! 🟢\n");
            break;
    }
}

void waitFor(int seconds) {
    printf("Waiting for %d seconds...\n", seconds);
    sleep(seconds);
}

void funnyTrafficLightController() {
    TrafficLight currentLight = RED;
    int cycles = 5; // Let's run this for a maximum of 5 cycles, because who wants to be stuck forever?

    for (int i = 0; i < cycles; i++) {
        switch (currentLight) {
            case RED:
                displayLight(RED);
                waitFor(5); // Red light lasts for 5 seconds.
                currentLight = GREEN; // Time to go, let's go go go!
                break;

            case GREEN:
                displayLight(GREEN);
                waitFor(5); // Green light lasts for 5 seconds.
                currentLight = YELLOW; // Slow down, it's almost time to stop!
                break;

            case YELLOW:
                displayLight(YELLOW);
                waitFor(2); // Yellow light lasts for 2 seconds.
                currentLight = RED; // Back to our friend, the red light.
                break;
        }
    }

    printf("That's all folks! The traffic light marathon is over, good luck out there! 🚦\n");
}

int main() {
    printf("🎉 Welcome to the Funny Traffic Light Controller! 🎉\n");
    funnyTrafficLightController();
    return 0;
}