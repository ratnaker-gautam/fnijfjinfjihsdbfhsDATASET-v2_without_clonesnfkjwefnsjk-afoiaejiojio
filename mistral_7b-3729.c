//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define MAX_APPLES 1000000
#define APPLE_WEIGHT 15
#define SEED 1337
#define BASE 3
#define PI 3.14159265358979323846

void apple_dance(int *apples, int size) {
    for (int i = 0; i < size; i++) {
        apples[i] = (apples[i] * BASE) % MAX_APPLES;
        apples[i] += (int) (10 * PI * sin(i * PI / 180.0));
    }
}

int main() {
    int apples[MAX_APPLES];
    int apples_left = 3;
    int apples_eaten = 0;
    int apples_in_bag = 0;
    int apples_in_basket = 0;

    srand(SEED);

    for (int i = 0; i < MAX_APPLES; i++) {
        apples[i] = i;
    }

    while (1) {
        apple_dance(apples, MAX_APPLES);

        if (apples_left <= 0) {
            printf("You ate all apples, game over!\n");
            exit(0);
        }

        if (rand() % 100 < 50) {
            apples_in_bag += rand() % (apples_left + 1);
            apples_left -= apples_in_bag;
            apples_eaten += apples_in_bag;
            apples_in_bag = 0;
            printf("You picked %d apples and ate them. Now you have %d apples left.\n", apples_in_bag, apples_left);
            usleep(500000);
        } else {
            apples_in_basket += apples[rand() % MAX_APPLES];
            apples[apples[rand() % MAX_APPLES]] = -1;
            apples_left--;
            apples_in_bag = 0;
            printf("You picked an apple from the tree with a weight of %d. Now you have %d apples in your basket.\n", apples_in_basket, apples_in_basket + apples_left);
            usleep(500000);
            apple_dance(apples, MAX_APPLES);
        }

        if (apples_eaten >= MAX_APPLES / 2) {
            printf("You have eaten half of all apples, congratulations! Now you have %d apples left.\n", apples_left + apples_in_bag);
            usleep(500000);
        }
    }

    return 0;
}