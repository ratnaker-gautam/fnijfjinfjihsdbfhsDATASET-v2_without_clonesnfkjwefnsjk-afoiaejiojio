//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 10
#define MAX_NAME 10

typedef struct {
    char name[MAX_NAME];
    char description[MAX_NAME];
} room_t;

room_t rooms[MAX_ROOM];
int current_room = 0;
int choice;

void display_menu() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("------------------------------\n");
    printf("| 1. Go North\n");
    printf("| 2. Go South\n");
    printf("| 3. Go East\n");
    printf("| 4. Go West\n");
    printf("| 5. Look around\n");
    printf("| 6. Exit\n");
    printf("------------------------------\n");
}

void display_room(room_t *room) {
    printf("%s\n", room->name);
    printf("%s\n", room->description);
}

void move_to_room(int direction) {
    switch (direction) {
        case 1:
            if (current_room > 0) {
                current_room--;
                printf("You move north.\n");
                printf("You are now in room %s.\n", rooms[current_room].name);
                display_room(&rooms[current_room]);
            } else {
                printf("You cannot move north.\n");
            }
            break;
        case 2:
            if (current_room < MAX_ROOM - 1) {
                current_room++;
                printf("You move south.\n");
                printf("You are now in room %s.\n", rooms[current_room].name);
                display_room(&rooms[current_room]);
            } else {
                printf("You cannot move south.\n");
            }
            break;
        case 3:
            if (current_room > 0) {
                current_room--;
                printf("You move east.\n");
                printf("You are now in room %s.\n", rooms[current_room].name);
                display_room(&rooms[current_room]);
            } else {
                printf("You cannot move east.\n");
            }
            break;
        case 4:
            if (current_room < MAX_ROOM - 1) {
                current_room++;
                printf("You move west.\n");
                printf("You are now in room %s.\n", rooms[current_room].name);
                display_room(&rooms[current_room]);
            } else {
                printf("You cannot move west.\n");
            }
            break;
        case 5:
            printf("You look around.\n");
            printf("You are in room %s.\n", rooms[current_room].name);
            display_room(&rooms[current_room]);
            break;
        case 6:
            exit(0);
        default:
            printf("Invalid input.\n");
            break;
    }
}

int main() {
    char name[MAX_NAME];
    char description[MAX_NAME];
    int i;

    for (i = 0; i < MAX_ROOM; i++) {
        strcpy(rooms[i].name, "Room");
        strcpy(rooms[i].description, "This is the first room.");
    }
    strcpy(rooms[0].name, "Hallway");
    strcpy(rooms[0].description, "You are in a dark hallway.");

    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("------------------------------\n");
    printf("| 1. Enter your name\n");
    printf("| 2. Start the game\n");
    printf("| 3. Quit\n");
    printf("------------------------------\n");
    printf("Your name: ");
    fgets(name, MAX_NAME, stdin);
    printf("Welcome %s!\n", name);

    while (1) {
        display_menu();
        printf("Your choice: ");
        fgets(name, MAX_NAME, stdin);
        choice = atoi(name);
        switch (choice) {
            case 1:
                printf("What is your name? ");
                fgets(name, MAX_NAME, stdin);
                printf("Welcome %s!\n", name);
                break;
            case 2:
                printf("Let's begin the adventure!\n");
                break;
            case 3:
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid input.\n");
                break;
        }
    }
    return 0;
}