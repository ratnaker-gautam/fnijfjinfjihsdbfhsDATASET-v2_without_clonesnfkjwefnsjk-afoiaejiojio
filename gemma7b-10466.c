//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5
#define GHOUL_SPEED 2
#define GHOUL_SOUND "boo.wav"

typedef struct Ghost {
    char name[20];
    int x, y;
    int speed_x, speed_y;
    FILE *sound_file;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].x = -1;
        ghosts[i].y = -1;
        ghosts[i].speed_x = 0;
        ghosts[i].speed_y = 0;
        ghosts[i].sound_file = NULL;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].x += ghosts[i].speed_x * time(NULL);
        ghosts[i].y += ghosts[i].speed_y * time(NULL);

        if (ghosts[i].x < 0 || ghosts[i].x > 10) {
            ghosts[i].speed_x *= -1;
        }

        if (ghosts[i].y < 0 || ghosts[i].y > 10) {
            ghosts[i].speed_y *= -1;
        }
    }
}

void playGhostSound() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].sound_file) {
            system("start") /* Play sound file */;
        }
    }
}

int main() {
    initializeGhosts();

    while (1) {
        moveGhosts();
        playGhostSound();

        // Display ghosts
        for (int i = 0; i < MAX_GHOULS; i++) {
            printf("Ghost %d: (%d, %d)\n", i + 1, ghosts[i].x, ghosts[i].y);
        }

        sleep(1);
    }

    return 0;
}