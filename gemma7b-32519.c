//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int haunt_level;
    int actions_taken;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = -1;
        ghosts[i].haunt_level = 0;
        ghosts[i].actions_taken = 0;
    }
}

void haunt(int room_num) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].room_num == room_num) {
            ghosts[i].actions_taken++;
            printf("A chilling moan echoes through the halls...\n");
            printf("Suddenly, a cold wind whips through the room...\n");
            printf("A feeling of dread washes over you...\n");
            printf("Suddenly, you hear footsteps approaching...\n");
            printf("A ghostly figure appears before you...\n");
            printf("The figure's eyes glow with an unnatural light...\n");
            printf("Do you flee or confront the spirit?\n");
            int choice = getchar();
            switch (choice) {
                case 'f':
                    printf("You flee in terror...\n");
                    ghosts[i].room_num = -1;
                    break;
                case 'c':
                    printf("You confront the spirit...\n");
                    ghosts[i].actions_taken++;
                    break;
            }
        }
    }
}

int main() {
    initializeGhosts();
    haunt(1);
    haunt(3);
    haunt(5);
    return 0;
}