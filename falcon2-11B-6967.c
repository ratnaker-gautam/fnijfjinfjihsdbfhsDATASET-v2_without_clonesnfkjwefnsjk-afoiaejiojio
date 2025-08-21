//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ROOMS 4
#define NUM_OBJECTS 3
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_NAME_LEN];
    char location[MAX_NAME_LEN];
} Room;

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_NAME_LEN];
} Object;

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_NAME_LEN];
} Item;

char rooms[NUM_ROOMS][MAX_NAME_LEN];
char objects[NUM_OBJECTS][MAX_NAME_LEN];
char items[NUM_OBJECTS][MAX_NAME_LEN];

int main() {
    int i;
    char input[MAX_NAME_LEN];

    printf("Welcome to the Adventure Game!\n");
    printf("You are standing in a dark and empty room.\n");

    while (1) {
        printf("What do you want to do?\n");
        printf("1. Look around\n");
        printf("2. Take an object\n");
        printf("3. Use an object\n");
        printf("4. Go to another room\n");
        printf("5. Quit\n");

        printf("> ");
        fgets(input, MAX_NAME_LEN, stdin);

        if (strcmp(input, "1") == 0) {
            printf("You look around and see a door to your right.\n");
            printf("The door leads to a dark and empty room.\n");
        } else if (strcmp(input, "2") == 0) {
            printf("You see a sword lying on the ground.\n");
            printf("You pick it up.\n");
            objects[0][0] = "sword";
            objects[0][1] = "A sharp, shining sword.";
        } else if (strcmp(input, "3") == 0) {
            printf("You don't have any objects.\n");
        } else if (strcmp(input, "4") == 0) {
            printf("Which room would you like to go to?\n");
            printf("1. Dark and empty room\n");
            printf("2. Room with a sword\n");
            printf("> ");
            fgets(input, MAX_NAME_LEN, stdin);

            if (strcmp(input, "1") == 0) {
                printf("You go to the dark and empty room.\n");
            } else if (strcmp(input, "2") == 0) {
                printf("You go to the room with the sword.\n");
            } else {
                printf("Invalid input. Please try again.\n");
            }
        } else if (strcmp(input, "5") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }

    return 0;
}