//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    char description[80];
    int north;
    int east;
    int south;
    int west;
} room;

typedef struct {
    char name[20];
    char description[80];
} item;

room rooms[MAX_ROOMS];
item items[MAX_ITEMS];

int current_room;
int inventory[MAX_ITEMS];

void print_welcome() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are in a dark forest. You can see a path leading north.\n");
}

void print_room() {
    room *r = &rooms[current_room];
    printf("%s\n", r->name);
    printf("%s\n", r->description);
    if (r->north != -1) {
        printf("There is a path leading north.\n");
    }
    if (r->east != -1) {
        printf("There is a path leading east.\n");
    }
    if (r->south != -1) {
        printf("There is a path leading south.\n");
    }
    if (r->west != -1) {
        printf("There is a path leading west.\n");
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i] != -1) {
            printf("You are carrying a %s.\n", items[inventory[i]].name);
        }
    }
}

int get_command() {
    char input[80];
    printf("> ");
    fgets(input, 80, stdin);
    if (strcmp(input, "north\n") == 0) {
        return 0;
    } else if (strcmp(input, "east\n") == 0) {
        return 1;
    } else if (strcmp(input, "south\n") == 0) {
        return 2;
    } else if (strcmp(input, "west\n") == 0) {
        return 3;
    } else if (strcmp(input, "take\n") == 0) {
        return 4;
    } else if (strcmp(input, "drop\n") == 0) {
        return 5;
    } else if (strcmp(input, "quit\n") == 0) {
        return 6;
    } else {
        return -1;
    }
}

void do_command(int command) {
    room *r = &rooms[current_room];
    switch (command) {
        case 0:
            if (r->north != -1) {
                current_room = r->north;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 1:
            if (r->east != -1) {
                current_room = r->east;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 2:
            if (r->south != -1) {
                current_room = r->south;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 3:
            if (r->west != -1) {
                current_room = r->west;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 4:
            for (int i = 0; i < MAX_ITEMS; i++) {
                if (items[i].name[0] != '\0' && inventory[i] == -1) {
                    inventory[i] = i;
                    printf("You took the %s.\n", items[i].name);
                    break;
                }
            }
            break;
        case 5:
            for (int i = 0; i < MAX_ITEMS; i++) {
                if (inventory[i] != -1) {
                    inventory[i] = -1;
                    printf("You dropped the %s.\n", items[i].name);
                    break;
                }
            }
            break;
        case 6:
            exit(0);
            break;
    }
}

int main() {
    print_welcome();
    while (1) {
        print_room();
        int command = get_command();
        do_command(command);
    }
    return 0;
}