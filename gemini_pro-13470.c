//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_DESC_LEN];
    char desc[MAX_DESC_LEN];
    int n_doors;
    int doors[4];
} Room;

Room rooms[MAX_ROOMS];
int cur_room = 0;

void init_rooms() {
    strcpy(rooms[0].name, "Starting Room");
    strcpy(rooms[0].desc, "You are in a small, dark room. There is a door to the north.");
    rooms[0].n_doors = 1;
    rooms[0].doors[0] = 1;

    strcpy(rooms[1].name, "Northern Room");
    strcpy(rooms[1].desc, "You are in a larger room, with a door to the south.");
    rooms[1].n_doors = 1;
    rooms[1].doors[0] = 0;

    strcpy(rooms[2].name, "Eastern Room");
    strcpy(rooms[2].desc, "You are in a dimly lit room, with a door to the west.");
    rooms[2].n_doors = 1;
    rooms[2].doors[0] = 3;

    strcpy(rooms[3].name, "Western Room");
    strcpy(rooms[3].desc, "You are in a small, dusty room, with a door to the east.");
    rooms[3].n_doors = 1;
    rooms[3].doors[0] = 2;

    strcpy(rooms[4].name, "Southern Room");
    strcpy(rooms[4].desc, "You are in a large, open room, with a door to the north.");
    rooms[4].n_doors = 1;
    rooms[4].doors[0] = 5;

    strcpy(rooms[5].name, "Northern Room");
    strcpy(rooms[5].desc, "You are back in the starting room.");
    rooms[5].n_doors = 1;
    rooms[5].doors[0] = 0;
}

void print_room_info() {
    printf("You are in the %s.\n", rooms[cur_room].name);
    printf("%s\n", rooms[cur_room].desc);
    printf("There are %d door(s) in this room:\n", rooms[cur_room].n_doors);
    for (int i = 0; i < rooms[cur_room].n_doors; i++) {
        printf(" - Door %d: %s\n", i + 1, rooms[rooms[cur_room].doors[i]].name);
    }
}

int main() {
    init_rooms();
    print_room_info();

    while (1) {
        char input[10];
        printf("> ");
        scanf("%s", input);

        if (strcmp(input, "n") == 0) {
            if (rooms[cur_room].n_doors > 0 && rooms[cur_room].doors[0] != -1) {
                cur_room = rooms[cur_room].doors[0];
                print_room_info();
            } else {
                printf("There is no door to the north.\n");
            }
        } else if (strcmp(input, "s") == 0) {
            if (rooms[cur_room].n_doors > 1 && rooms[cur_room].doors[1] != -1) {
                cur_room = rooms[cur_room].doors[1];
                print_room_info();
            } else {
                printf("There is no door to the south.\n");
            }
        } else if (strcmp(input, "e") == 0) {
            if (rooms[cur_room].n_doors > 2 && rooms[cur_room].doors[2] != -1) {
                cur_room = rooms[cur_room].doors[2];
                print_room_info();
            } else {
                printf("There is no door to the east.\n");
            }
        } else if (strcmp(input, "w") == 0) {
            if (rooms[cur_room].n_doors > 3 && rooms[cur_room].doors[3] != -1) {
                cur_room = rooms[cur_room].doors[3];
                print_room_info();
            } else {
                printf("There is no door to the west.\n");
            }
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}