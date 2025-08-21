//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_YEARS 100
#define CHANCE_OF_INVASION 0.05

struct alien {
    char name[20];
    int strength;
    int technology;
    int hostility;
};

void generate_aliens(struct alien aliens[]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].name[0] = '\0';
        aliens[i].strength = rand() % 101;
        aliens[i].technology = rand() % 101;
        aliens[i].hostility = rand() % 101;
    }
}

int main() {
    int i, j;
    int num_aliens = 0;
    struct alien aliens[MAX_ALIENS];
    int years_to_invasion = 0;
    int years = 0;

    srand(time(NULL));
    generate_aliens(aliens);

    while (years < MAX_YEARS && num_aliens == 0) {
        for (i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].name[0]!= '\0') {
                num_aliens++;
                printf("Year %d: Alien invasion led by %s!\n", years + 1, aliens[i].name);
                break;
            }
        }
        years++;
    }

    if (years_to_invasion == 0) {
        printf("No alien invasion detected within %d years.\n", MAX_YEARS);
    }

    return 0;
}