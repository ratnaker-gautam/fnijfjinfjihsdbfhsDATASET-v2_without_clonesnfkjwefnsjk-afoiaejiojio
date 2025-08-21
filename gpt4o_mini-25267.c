//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SCENES 5
#define MAX_ITEMS 3
#define NAME_LENGTH 50

typedef struct {
    char description[100];
    char items[MAX_ITEMS][NAME_LENGTH];
    int item_count;
    int visited;
} Scene;

void initialize_scenes(Scene scenes[]) {
    strcpy(scenes[0].description, "You find yourself in a dark, creepy hallway.");
    scenes[0].item_count = 0;
    scenes[0].visited = 0;

    strcpy(scenes[1].description, "The walls are covered in cobwebs. A flickering light reveals an old door.");
    scenes[1].item_count = 0;
    scenes[1].visited = 0;

    strcpy(scenes[2].description, "You've entered a dusty library filled with ancient books.");
    strcpy(scenes[2].items[0], "Ancient Tome");
    scenes[2].item_count = 1;
    scenes[2].visited = 0;

    strcpy(scenes[3].description, "A chilling wind blows through the shattered window.");
    strcpy(scenes[3].items[0], "Cursed Amulet");
    scenes[3].item_count = 1;
    scenes[3].visited = 0;

    strcpy(scenes[4].description, "You stand before a grand staircase leading to darkness above.");
    strcpy(scenes[4].items[0], "Mystery Key");
    scenes[4].item_count = 1;
    scenes[4].visited = 0;
}

void display_scene(Scene scene) {
    printf("%s\n", scene.description);
    if (scene.item_count > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < scene.item_count; i++) {
            printf("- %s\n", scene.items[i]);
        }
    }
}

int main() {
    Scene scenes[MAX_SCENES];
    int current_scene = 0;
    char choice[NAME_LENGTH];
    int exit_flag = 0;

    initialize_scenes(scenes);
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You find yourself in a spooky place filled with eerie sights.\n");

    while (!exit_flag) {
        if (!scenes[current_scene].visited) {
            display_scene(scenes[current_scene]);
            scenes[current_scene].visited = 1;
        } else {
            printf("You are back in the same scene.\n");
        }

        printf("What do you want to do? (explore/take/exit): ");
        scanf("%s", choice);

        if (strcmp(choice, "explore") == 0) {
            printf("You explore the area...\n");
            current_scene = (current_scene + 1) % MAX_SCENES; // Move to next scene
        } else if (strcmp(choice, "take") == 0) {
            if (scenes[current_scene].item_count > 0) {
                printf("You take the %s.\n", scenes[current_scene].items[0]);
                scenes[current_scene].item_count--; // Decrease item count
            } else {
                printf("There are no items here to take!\n");
            }
        } else if (strcmp(choice, "exit") == 0) {
            exit_flag = 1;
            printf("Exiting the haunted house. You've survived!\n");
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}