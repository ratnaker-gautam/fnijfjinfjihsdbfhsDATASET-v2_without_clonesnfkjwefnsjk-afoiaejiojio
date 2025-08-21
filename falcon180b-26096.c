//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 100
#define CHANCE_OF_LIFE 0.1
#define CHANCE_OF_INTELLIGENCE 0.01
#define CHANCE_OF_COMMUNICATION 0.001
#define CHANCE_OF_INVASION 0.0001

typedef struct {
    int is_alive;
    int has_intelligence;
    int can_communicate;
} Civilization;

int main() {
    srand(time(NULL));

    Civilization civilizations[MAX_CIVILIZATIONS];
    int num_civilizations = 0;
    int year = 0;

    while (num_civilizations < MAX_CIVILIZATIONS && year < MAX_YEARS) {
        if (rand() % 100 < CHANCE_OF_LIFE) {
            civilizations[num_civilizations].is_alive = 1;
            num_civilizations++;
        }

        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].is_alive && civilizations[i].has_intelligence && civilizations[i].can_communicate && rand() % 1000 < CHANCE_OF_INVASION) {
                printf("Invasion detected in year %d by civilization %d!\n", year, i);
            }

            if (civilizations[i].is_alive && civilizations[i].has_intelligence && rand() % 100 < CHANCE_OF_COMMUNICATION) {
                printf("Civilization %d has developed communication technology in year %d!\n", i, year);
                civilizations[i].can_communicate = 1;
            }

            if (civilizations[i].is_alive && rand() % 100 < CHANCE_OF_INTELLIGENCE) {
                printf("Civilization %d has developed intelligence in year %d!\n", i, year);
                civilizations[i].has_intelligence = 1;
            }
        }

        year++;
    }

    return 0;
}