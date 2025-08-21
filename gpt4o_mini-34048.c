//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GHOSTS 10
#define MAX_ROOMS 5
#define ROOM_SIZE 100

typedef struct {
    char name[20];
    int eerie_level;
} Ghost;

typedef struct {
    char name[20];
    char description[100];
    Ghost ghosts[MAX_GHOSTS];
    int ghost_count;
} Room;

Room haunted_house[MAX_ROOMS];

void initialize_house() {
    strcpy(haunted_house[0].name, "Basement of Whispers");
    strcpy(haunted_house[0].description, "A damp, shadowy realm where echoes of unwritten words linger.");

    strcpy(haunted_house[1].name, "Hall of Forgotten Shadows");
    strcpy(haunted_house[1].description, "A long corridor lined with portraits whose eyes follow you.");

    strcpy(haunted_house[2].name, "Chamber of Shattered Memories");
    strcpy(haunted_house[2].description, "Fragments of the past reside in the crevices, waiting to be fused.");

    strcpy(haunted_house[3].name, "The Luminous Void");
    strcpy(haunted_house[3].description, "A surreal expanse filled with floating lights and the echo of distant laughter.");

    strcpy(haunted_house[4].name, "The Clock Tower");
    strcpy(haunted_house[4].description, "Time stands still here as the clock ticks backwards, announcing the arrival of time lost.");

    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        haunted_house[i].ghost_count = rand() % MAX_GHOSTS;
        for (int j = 0; j < haunted_house[i].ghost_count; j++) {
            sprintf(haunted_house[i].ghosts[j].name, "Specter %d", j + 1);
            haunted_house[i].ghosts[j].eerie_level = rand() % 101;
        }
    }
}

void explore_room(int room_index) {
    printf("\nEntering: %s\n", haunted_house[room_index].name);
    printf("Description: %s\n", haunted_house[room_index].description);
    printf("You are not alone...\n");

    if (haunted_house[room_index].ghost_count == 0) {
        printf("The room is eerily silent, as if waiting for something to happen.\n");
    } else {
        for (int j = 0; j < haunted_house[room_index].ghost_count; j++) {
            printf("You see %s with an eerie level of %d. \n", 
                   haunted_house[room_index].ghosts[j].name, 
                   haunted_house[room_index].ghosts[j].eerie_level);
        }
    }
}

void navigate_halls() {
    int choice;
    do {
        printf("\nChoose a room to explore (0-%d) or enter -1 to exit:\n", MAX_ROOMS - 1);
        for (int i = 0; i < MAX_ROOMS; i++) {
            printf("%d: %s\n", i, haunted_house[i].name);
        }

        scanf("%d", &choice);
        if (choice >= 0 && choice < MAX_ROOMS) {
            explore_room(choice);
        } else if (choice != -1) {
            printf("An uncanny chill runs through the air. Dare to choose again.\n");
        }
    } while (choice != -1);

    printf("You have escaped the haunted house... or did you?\n");
}

int main() {
    printf("Welcome to the Haunted House Simulator: A Surreal Journey.\n");
    initialize_house();
    navigate_halls();

    printf("As you walk out, whispers follow you into the night.\n");
    return 0;
}