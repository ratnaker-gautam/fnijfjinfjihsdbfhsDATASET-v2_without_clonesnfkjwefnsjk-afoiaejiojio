//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    float movement_speed;
    int health;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"The Butcher", 1, 0.5f, 100},
    {"The Bloody Mary", 3, 0.2f, 80},
    {"The Ghostly Bride", 2, 0.3f, 90},
    {"The Mad Monk", 4, 0.4f, 70},
    {"The Raggy Witch", 5, 0.6f, 60}
};

void move_ghosts() {
    int i;
    for (i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].room_num = (ghosts[i].room_num + (int)(rand() % 3)) % 5;
    }
}

void interact_with_ghosts() {
    int i;
    for (i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].health > 0) {
            printf("You hear a ghostly moan from room %d.\n", ghosts[i].room_num);
            printf("Suddenly, a ghostly hand grabs you and pulls you into the room.\n");
            printf("You are trapped in a terrifying battle with %s.\n", ghosts[i].name);
            // Add your own code here to handle the battle
        }
    }
}

int main() {
    int i;
    srand(time(NULL));

    // Move the ghosts around
    move_ghosts();

    // Interact with the ghosts
    interact_with_ghosts();

    return 0;
}