//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    char name[20];
    printf("Welcome to the Adventure Game!\n");
    printf("Please enter your name:\n");
    fgets(name, sizeof(name), stdin);
    printf("Hello %s, let's begin!\n", name);

    int room = 1;
    char* directions[] = {"north", "south", "east", "west"};
    char* exits[] = {"north", "south", "east", "west"};

    char command[50];
    while (1) {
        printf("You are in room %d.\n", room);
        printf("You can go %s, %s, %s, or %s.\n", directions[0], directions[1], directions[2], directions[3]);
        printf("What would you like to do?\n");
        fgets(command, sizeof(command), stdin);

        int direction = 0;
        for (int i = 0; i < 4; i++) {
            if (strcmp(command, directions[i]) == 0) {
                direction = i;
                break;
            }
        }

        if (direction == 0) {
            printf("Please choose a direction.\n");
            continue;
        }

        if (strcmp(exits[direction], command) == 0) {
            room++;
        } else {
            printf("You can't go that way.\n");
        }

        if (room == 4) {
            printf("Congratulations! You have won the game.\n");
            break;
        }
    }

    return 0;
}