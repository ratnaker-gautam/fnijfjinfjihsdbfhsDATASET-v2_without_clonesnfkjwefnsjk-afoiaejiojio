//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room;
    int health;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Mr. Bartholomew", 1, 100},
    {"Ms. Abigail", 2, 80},
    {"Mr. Henderson", 3, 60},
    {"The Bloody Countess", 4, 40},
    {"The Babbling Ghost", 5, 20}
};

void generate_noise(int intensity) {
    switch (intensity) {
        case 0:
            printf("Silence...");
            break;
        case 1:
            printf("Whispers...");
            break;
        case 2:
            printf("Screams...");
            break;
        case 3:
            printf("Howls...");
            break;
        case 4:
            printf("Cries...");
            break;
        case 5:
            printf("Demons...");
            break;
    }
}

void move_ghosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].room = (ghosts[i].room + 1) % 5;
    }
}

int main() {
    srand(time(NULL));

    int intensity = rand() % 5;
    generate_noise(intensity);

    move_ghosts();

    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("Ghost %s is in room %d.\n", ghosts[i].name, ghosts[i].room);
    }

    return 0;
}