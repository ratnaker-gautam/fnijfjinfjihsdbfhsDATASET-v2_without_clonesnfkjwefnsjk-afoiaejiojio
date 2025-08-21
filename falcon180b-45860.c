//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum light {
    RED,
    YELLOW,
    GREEN
};

void switch_light(enum light current, enum light next) {
    switch (current) {
        case RED:
            printf("Switching from red to %s\n", next == GREEN? "green" : "yellow");
            break;
        case YELLOW:
            printf("Switching from yellow to %s\n", next == RED? "red" : "green");
            break;
        case GREEN:
            printf("Switching from green to %s\n", next == YELLOW? "yellow" : "red");
            break;
    }
}

int main() {
    enum light current_light = RED;
    int red_duration = 10;
    int yellow_duration = 5;
    int green_duration = 15;

    srand(time(NULL));

    while (1) {
        switch_light(current_light, (enum light)rand() % 3);

        switch (current_light) {
            case RED:
                printf("The light is red. Please wait...\n");
                fflush(stdout);
                sleep(red_duration);
                break;
            case YELLOW:
                printf("The light is yellow. Get ready...\n");
                fflush(stdout);
                sleep(yellow_duration);
                break;
            case GREEN:
                printf("The light is green. Go!\n");
                fflush(stdout);
                sleep(green_duration);
                break;
        }
    }

    return 0;
}