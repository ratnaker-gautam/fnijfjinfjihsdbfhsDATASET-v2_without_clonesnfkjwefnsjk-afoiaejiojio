//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STAR_COUNT 100
#define ALIEN_COUNT 10
#define EVENT_COUNT 5

typedef struct {
    int x;
    int y;
} Star;

void initStars(Star stars[STAR_COUNT]) {
    for (int i = 0; i < STAR_COUNT; i++) {
        stars[i].x = i % 10;
        stars[i].y = i / 10;
    }
}

int isNearby(Star star1, Star star2) {
    return (star1.x - star2.x) * (star1.x - star2.x) +
           (star1.y - star2.y) * (star1.y - star2.y) <= 2;
}

int main() {
    srand(time(NULL));

    Star stars[STAR_COUNT];
    initStars(stars);

    printf("Romeo: The night is calm, the stars are bright.\n");
    printf("     I ponder on the meaning of the cosmos,\n");
    printf("     And wonder if we are alone in the universe.\n");

    int aliens[ALIEN_COUNT];
    for (int i = 0; i < ALIEN_COUNT; i++) {
        int index = rand() % STAR_COUNT;
        aliens[i] = index;

        stars[index].x = -1; // mark as occupied

        printf("Juliet: A sudden movement, a star is different.\n");
        printf("       Is it a new constellation, or something more sinister?\n");
    }

    int encounters = 0;
    for (int i = 0; i < ALIEN_COUNT; i++) {
        for (int j = 0; j < i; j++) {
            if (isNearby(stars[aliens[i]], stars[aliens[j]])) {
                encounters++;
                printf("Montague: An encounter, a proximity of aliens!\n");
                printf("        The probability of invasion is %d%%!\n", encounters * 100 / EVENT_COUNT);
                break;
            }
        }
    }

    printf("Capulet: The night has passed, no invasion yet.\n");
    printf("       The stars are once again a symbol of hope.\n");

    return 0;
}