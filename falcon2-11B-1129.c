//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[100];
    char* direction = "north";
    char* currentRoom = "entrance";

    while (true) {
        printf("You are in the %s.\n", currentRoom);
        printf("What do you want to do? ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "north") == 0) {
            printf("You move %s.\n", direction);
            if (strcmp(currentRoom, "entrance") == 0) {
                currentRoom = "dungeon";
            } else if (strcmp(currentRoom, "dungeon") == 0) {
                currentRoom = "boss";
            } else if (strcmp(currentRoom, "boss") == 0) {
                currentRoom = "victory";
            } else {
                printf("You cannot go %s.\n", direction);
            }
        } else if (strcmp(input, "south") == 0) {
            printf("You move %s.\n", direction);
            if (strcmp(currentRoom, "entrance") == 0) {
                currentRoom = "dungeon";
            } else if (strcmp(currentRoom, "dungeon") == 0) {
                currentRoom = "boss";
            } else if (strcmp(currentRoom, "boss") == 0) {
                currentRoom = "victory";
            } else {
                printf("You cannot go %s.\n", direction);
            }
        } else if (strcmp(input, "east") == 0) {
            printf("You move %s.\n", direction);
            if (strcmp(currentRoom, "entrance") == 0) {
                currentRoom = "dungeon";
            } else if (strcmp(currentRoom, "dungeon") == 0) {
                currentRoom = "boss";
            } else if (strcmp(currentRoom, "boss") == 0) {
                currentRoom = "victory";
            } else {
                printf("You cannot go %s.\n", direction);
            }
        } else if (strcmp(input, "west") == 0) {
            printf("You move %s.\n", direction);
            if (strcmp(currentRoom, "entrance") == 0) {
                currentRoom = "dungeon";
            } else if (strcmp(currentRoom, "dungeon") == 0) {
                currentRoom = "boss";
            } else if (strcmp(currentRoom, "boss") == 0) {
                currentRoom = "victory";
            } else {
                printf("You cannot go %s.\n", direction);
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}