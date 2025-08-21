//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_DAYS 1000

struct alien {
    int x;
    int y;
    int z;
    int speed;
};

struct day {
    int aliens_arrived;
};

void init_aliens(struct alien aliens[]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 1000;
        aliens[i].y = rand() % 1000;
        aliens[i].z = rand() % 1000;
        aliens[i].speed = rand() % 10 + 1;
    }
}

void move_aliens(struct alien aliens[], int days) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x += aliens[i].speed * days;
        aliens[i].y += aliens[i].speed * days;
        aliens[i].z += aliens[i].speed * days;
    }
}

int count_aliens_in_range(struct alien aliens[], int x, int y, int z, int range) {
    int count = 0;
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].x >= x - range && aliens[i].x <= x + range &&
            aliens[i].y >= y - range && aliens[i].y <= y + range &&
            aliens[i].z >= z - range && aliens[i].z <= z + range) {
            count++;
        }
    }
    return count;
}

int main() {
    srand(time(NULL));

    struct alien aliens[MAX_ALIENS];
    init_aliens(aliens);

    int days = 0;
    while (days < MAX_DAYS) {
        int aliens_arrived = 0;

        for (int i = 0; i < MAX_ALIENS; i++) {
            int x = aliens[i].x / 1000;
            int y = aliens[i].y / 1000;
            int z = aliens[i].z / 1000;

            if (x == 0 && y == 0 && z == 0) {
                // Alien arrived at Earth
                aliens_arrived++;
            } else {
                // Move the alien
                move_aliens(aliens, 1);
            }
        }

        if (aliens_arrived > 0) {
            printf("Day %d: %d aliens arrived.\n", days + 1, aliens_arrived);
        }

        days++;
    }

    return 0;
}