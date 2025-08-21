//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRATITUDE_LEVELS 5
#define GRATITUDE_POINTS 100

typedef struct {
    int level;
    int points;
} gratitude_t;

gratitude_t gratitude[GRATITUDE_LEVELS];

void init_gratitude() {
    int i;

    for (i = 0; i < GRATITUDE_LEVELS; i++) {
        gratitude[i].level = i;
        gratitude[i].points = GRATITUDE_POINTS * i / (GRATITUDE_LEVELS - 1);
    }
}

void add_point(int level) {
    int i;

    for (i = 0; i < GRATITUDE_LEVELS; i++) {
        if (level >= gratitude[i].level) {
            break;
        }
    }

    gratitude[i].points += GRATITUDE_POINTS;
}

void print_gratitude() {
    int i;

    for (i = 0; i < GRATITUDE_LEVELS; i++) {
        printf("%d. Level: %d, Points: %d\n", i + 1, gratitude[i].level, gratitude[i].points);
    }
}

int main() {
    srand(time(NULL));
    init_gratitude();

    while (1) {
        int level = rand() % GRATITUDE_LEVELS;
        add_point(level);
        print_gratitude();

        if (gratitude[GRATITUDE_LEVELS - 1].points >= GRATITUDE_POINTS * GRATITUDE_LEVELS) {
            break;
        }
    }

    return 0;
}