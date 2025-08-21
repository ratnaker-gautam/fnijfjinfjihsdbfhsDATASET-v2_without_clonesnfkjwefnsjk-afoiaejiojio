//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 100

struct civilization {
    int technology_level;
    int hostility;
    int discovered_earth;
};

int main() {
    srand(time(NULL));

    struct civilization civilizations[MAX_CIVILIZATIONS];
    int num_civilizations = 0;
    int year = 0;

    while (num_civilizations < MAX_CIVILIZATIONS) {
        int technology = rand() % 101;
        int hostility = rand() % 101;
        civilizations[num_civilizations].technology_level = technology;
        civilizations[num_civilizations].hostility = hostility;
        civilizations[num_civilizations].discovered_earth = 0;
        num_civilizations++;
    }

    while (year < MAX_YEARS) {
        int num_discoveries = 0;

        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].technology_level >= 100 &&!civilizations[i].discovered_earth) {
                civilizations[i].discovered_earth = 1;
                num_discoveries++;
            }
        }

        if (num_discoveries == 0) {
            year++;
            continue;
        }

        int invasion_probability = 0;

        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].discovered_earth && civilizations[i].hostility >= 50) {
                invasion_probability += civilizations[i].technology_level;
            }
        }

        if (invasion_probability > 0) {
            printf("Invasion detected in year %d!\n", year);
            break;
        }

        year++;
    }

    if (year == MAX_YEARS) {
        printf("No invasion detected after %d years.\n", MAX_YEARS);
    }

    return 0;
}