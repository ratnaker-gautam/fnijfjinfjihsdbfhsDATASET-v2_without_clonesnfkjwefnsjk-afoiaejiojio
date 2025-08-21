//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char description[MAX_LEN];
    char* next;
} Room;

Room rooms[5] = {
    {"You are in a small room. There is a door to the north.", NULL},
    {"This is a dark room. There are exits to the east and west.", "east"},
    {"You are in a large room with many doors. Exits are to the north, south, east, and west.", "east"},
    {"This is a dimly lit room with a single exit to the south.", "south"},
    {"Congratulations! You have reached the end of the adventure.", NULL}
};

int main() {
    int currentRoom = 0;
    char command[MAX_LEN];

    while (1) {
        printf("%s\n%s\n", rooms[currentRoom].description,
            currentRoom == 4 ? "You have won!" : "> ");
        fgets(command, MAX_LEN, stdin);
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "quit") == 0) {
            break;
        }

        if (strcmp(command, "go") == 0) {
            char* direction = strtok(command, " ");
            if (strcmp(direction, "north") == 0) {
                currentRoom = (currentRoom + 3) % 5;
            } else if (strcmp(direction, "east") == 0) {
                if (rooms[currentRoom].next != NULL) {
                    int index = 0;
                    while (rooms[index].next != NULL) {
                        if (strcmp(rooms[index].next, command) == 0) {
                            currentRoom = index;
                            break;
                        }
                        index++;
                    }
                }
            }
        }
    }

    return 0;
}