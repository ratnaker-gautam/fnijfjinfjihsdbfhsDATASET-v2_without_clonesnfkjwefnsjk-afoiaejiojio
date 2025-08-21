//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_GREEN 3
#define PEDESTRIAN_RED 4

int main() {
    int state = RED;
    int pedestrianState = PEDESTRIAN_RED;
    int timer = 0;

    while (1) {
        switch (state) {
            case RED:
                printf("Romeo, Romeo, wherefore art thou Romeo?\n");
                printf("Deny thy father and refuse thy name;\n");
                printf("Or, if thou wilt not, be but sworn my love,\n");
                printf("And I'll no longer be a Capulet.\n");
                state = GREEN;
                break;
            case GREEN:
                printf("It is the east, and Juliet is the sun.\n");
                printf("Arise, fair sun, and kill the envious moon,\n");
                printf("Who is already sick and pale with grief,\n");
                printf("Of her vestal livery, is but sick and green\n");
                state = YELLOW;
                break;
            case YELLOW:
                printf("And none but fools do wear it; cast it off.\n");
                printf("O, that I were a glove upon that hand,\n");
                printf("That I might touch that cheek!\n");
                state = RED;
                break;
            case PEDESTRIAN_GREEN:
                printf("My bounty is as boundless as the sea,\n");
                printf("My love as deep; the more I give to thee,\n");
                printf("The more I have, for both are infinite.\n");
                pedestrianState = PEDESTRIAN_RED;
                break;
            case PEDESTRIAN_RED:
                printf("Good night, good night! Parting is such sweet sorrow,\n");
                printf("That I shall say good night till it be morrow.\n");
                printf("Sleep dwell upon thine eyes, peace in thy breast!\n");
                pedestrianState = PEDESTRIAN_GREEN;
                break;
            default:
                printf("Something went wrong with the traffic light controller!\n");
                exit(1);
        }

        timer++;
        if (timer == 10) {
            timer = 0;
            state = (state + 1) % 4;
        }

        sleep(1);
    }

    return 0;
}