//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int is_active;
} Ghost;

Ghost ghouls[MAX_GHOULS];

void initialize_ghosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghouls[i].name[0] = '\0';
        ghouls[i].room_num = -1;
        ghouls[i].is_active = 0;
    }
}

void activate_ghost(char *name, int room_num) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghouls[i].name[0] == '\0') {
            strcpy(ghouls[i].name, name);
            ghouls[i].room_num = room_num;
            ghouls[i].is_active = 1;
            break;
        }
    }
}

void simulate_haunted_house() {
    initialize_ghosts();
    activate_ghost("Mr. Jones", 3);
    activate_ghost("Miss Emily", 5);
    activate_ghost("The Poltergeist", 2);

    srand(time(NULL));

    int current_room = 1;
    int next_room = rand() % 6 + 1;

    while (current_room != next_room) {
        printf("You are in room %d.\n", current_room);

        if (ghouls[0].is_active && current_room == ghouls[0].room_num) {
            printf("Suddenly, you hear a creepy sound... \n");
            printf("It seems that %s is nearby...\n", ghouls[0].name);
        }

        current_room = next_room;
        next_room = rand() % 6 + 1;
    }

    printf("You have escaped the haunted house!\n");
}

int main() {
    simulate_haunted_house();

    return 0;
}