//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int health;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Jack", 1, 100},
    {"Mary", 2, 80},
    {"Bob", 3, 60},
    {"Alice", 4, 40},
    {"Tom", 5, 20}
};

void move_ghosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].room_num = rand() % 5 + 1;
    }
}

void interact_with_ghosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("You encounter %s in room %d.\n", ghosts[i].name, ghosts[i].room_num);

        switch (rand() % 3) {
            case 0:
                printf("They attack you, but you survive.\n");
                ghosts[i].health -= 20;
                break;
            case 1:
                printf("They try to scare you, but you remain calm.\n");
                ghosts[i].health -= 10;
                break;
            case 2:
                printf("You manage to appease them, and they leave you alone.\n");
                ghosts[i].health -= 5;
                break;
        }

        if (ghosts[i].health <= 0) {
            printf("You manage to kill %s.\n", ghosts[i].name);
            ghosts[i].health = 100;
        }
    }
}

int main() {
    move_ghosts();
    interact_with_ghosts();

    return 0;
}