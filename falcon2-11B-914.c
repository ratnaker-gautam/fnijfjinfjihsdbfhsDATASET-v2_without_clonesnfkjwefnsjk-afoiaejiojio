//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100

void print_room(char* name, char* description) {
    printf("You are in %s.\n", name);
    printf("%s\n", description);
}

void move_player(char* direction) {
    if (strcmp(direction, "north") == 0) {
        printf("You walk north.\n");
    } else if (strcmp(direction, "south") == 0) {
        printf("You walk south.\n");
    } else if (strcmp(direction, "east") == 0) {
        printf("You walk east.\n");
    } else if (strcmp(direction, "west") == 0) {
        printf("You walk west.\n");
    } else {
        printf("You cannot go that way.\n");
    }
}

int main() {
    char room[MAX_LENGTH];
    char player_position[MAX_LENGTH];

    printf("You are in a dark room.\n");
    printf("To the north is a door.\n");
    printf("To the south is a door.\n");
    printf("To the east is a door.\n");
    printf("To the west is a door.\n");

    strcpy(room, "dark room");
    strcpy(player_position, "north");

    while (strcmp(player_position, "north")!= 0 && strcmp(player_position, "south")!= 0 && strcmp(player_position, "east")!= 0 && strcmp(player_position, "west")!= 0) {
        printf("What do you want to do?\n");
        scanf(" %s", player_position);

        if (strcmp(player_position, "north") == 0) {
            strcpy(player_position, "north");
            print_room(room, "You walk into a brightly lit room. There is a door to the east.");
        } else if (strcmp(player_position, "south") == 0) {
            strcpy(player_position, "south");
            print_room(room, "You walk into a dimly lit room. There is a door to the west.");
        } else if (strcmp(player_position, "east") == 0) {
            strcpy(player_position, "east");
            print_room(room, "You walk into a dark room. There is a door to the north.");
        } else if (strcmp(player_position, "west") == 0) {
            strcpy(player_position, "west");
            print_room(room, "You walk into a dimly lit room. There is a door to the south.");
        } else {
            printf("Invalid command.\n");
        }
    }

    if (strcmp(player_position, "north") == 0) {
        strcpy(player_position, "north");
        print_room(room, "You walk into a brightly lit room. There is a door to the east.");
    } else if (strcmp(player_position, "south") == 0) {
        strcpy(player_position, "south");
        print_room(room, "You walk into a dimly lit room. There is a door to the west.");
    } else if (strcmp(player_position, "east") == 0) {
        strcpy(player_position, "east");
        print_room(room, "You walk into a dark room. There is a door to the north.");
    } else if (strcmp(player_position, "west") == 0) {
        strcpy(player_position, "west");
        print_room(room, "You walk into a dimly lit room. There is a door to the south.");
    } else {
        printf("Invalid command.\n");
    }

    printf("You win! (or do you?)\n");

    return 0;
}