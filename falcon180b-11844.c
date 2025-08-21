//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_DISTANCE 1000000000

struct alien {
    int x, y, z;
    int speed;
};

void init_aliens(struct alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = rand() % MAX_DISTANCE;
        aliens[i].y = rand() % MAX_DISTANCE;
        aliens[i].z = rand() % MAX_DISTANCE;
        aliens[i].speed = rand() % 1000 + 1;
    }
}

int check_distance(int x1, int y1, int z1, int x2, int y2, int z2) {
    int distance = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2) + pow(z2 - z1, 2));
    if (distance <= MAX_DISTANCE) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    int num_aliens;
    printf("Enter the number of aliens: ");
    scanf("%d", &num_aliens);

    struct alien aliens[num_aliens];
    init_aliens(aliens, num_aliens);

    int earth_x = 0, earth_y = 0, earth_z = 0;
    int num_aliens_invading = 0;

    while (1) {
        for (int i = 0; i < num_aliens; i++) {
            if (check_distance(aliens[i].x, aliens[i].y, aliens[i].z, earth_x, earth_y, earth_z) && aliens[i].speed > 0) {
                num_aliens_invading++;
            }
            aliens[i].x += aliens[i].speed;
            aliens[i].y += aliens[i].speed;
            aliens[i].z += aliens[i].speed;
        }
        if (num_aliens_invading == num_aliens) {
            printf("Invasion successful!\n");
            break;
        }
        printf("Invasion failed.\n");
        num_aliens_invading = 0;
    }

    return 0;
}