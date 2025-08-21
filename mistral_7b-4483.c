//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LEN 100
#define ROOMS 5

typedef struct {
    char name[MAX_LEN];
    char description[MAX_LEN];
    char *next;
} room;

room rooms[ROOMS];

void initRooms() {
    int i;
    room *temp;

    for(i = 0; i < ROOMS; i++) {
        strcpy(rooms[i].name, "");
        strcpy(rooms[i].description, "");
        rooms[i].next = NULL;
    }

    strcpy(rooms[0].name, "Kitchen");
    strcpy(rooms[0].description, "You are in the kitchen. There is a refrigerator and a door leading to the living room.");

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You are in the living room. There is a sofa, a TV and a door leading to the kitchen.");

    strcpy(rooms[2].name, "Bedroom");
    strcpy(rooms[2].description, "You are in the bedroom. There is a bed and a door leading to the bathroom.");

    strcpy(rooms[3].name, "Bathroom");
    strcpy(rooms[3].description, "You are in the bathroom. There is a shower and a sink.");

    strcpy(rooms[4].name, "Garden");
    strcpy(rooms[4].description, "You are in the garden. There are flowers and a door leading back to the house.");

    rooms[0].next = &rooms[1];
    rooms[1].next = &rooms[0];
    rooms[2].next = &rooms[1];
    rooms[3].next = &rooms[2];
    rooms[4].next = &rooms[0];
}

void printRoom(room *r) {
    printf("\n%s\n%s", r->name, r->description);
}

void moveRoom(room **current, char *direction) {
    if(!*current) {
        printf("You are already in that room.\n");
        return;
    }

    room *next = (*current)->next;
    if(!strcmp((*current)->name, "Kitchen") && !strcmp(direction, "living room")) {
        next = &rooms[1];
    } else if(!strcmp((*current)->name, "Living Room") && !strcmp(direction, "kitchen")) {
        next = &rooms[0];
    } else if(!strcmp((*current)->name, "Bedroom") && !strcmp(direction, "bathroom")) {
        next = &rooms[3];
    } else if(!strcmp((*current)->name, "Bathroom") && !strcmp(direction, "bedroom")) {
        next = &rooms[2];
    } else if(!strcmp((*current)->name, "Garden") && !strcmp(direction, "house")) {
        next = &rooms[0];
    } else {
        printf("There is no door in that direction.\n");
        return;
    }

    *current = next;
}

int main() {
    int i;
    char command[MAX_LEN];
    room *current = NULL;

    initRooms();

    while(1) {
        printRoom(current);
        printf("\nCommand: ");
        scanf("%s", command);

        if(!strcmp(command, "quit")) {
            break;
        } else if(!strcmp(command, "go")) {
            char *direction;
            char *token;

            token = strtok(command, " ");
            if(!token) {
                printf("You need to specify a direction to go.\n");
                continue;
            }

            direction = strtok(NULL, " ");
            if(!direction) {
                printf("You need to specify a direction to go.\n");
                continue;
            }

            moveRoom(&current, direction);
        } else {
            printf("Unknown command.\n");
        }
    }

    return 0;
}