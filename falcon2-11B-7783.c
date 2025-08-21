//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOM_SIZE 20
#define MAX_ROOMS 50

typedef struct {
    int x, y;
    char name[20];
    char description[100];
} Room;

Room rooms[MAX_ROOMS];

int main(int argc, char *argv[]) {
    srand(time(0));

    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Room ");
        strcpy(rooms[i].description, "This is a ");
        sprintf(rooms[i].description + strlen(rooms[i].description), "%d", rand() % 10);
        sprintf(rooms[i].description + strlen(rooms[i].description), " room.");
    }

    int current_room = 0;
    char input[100];
    while (1) {
        printf("You are in the %s\n", rooms[current_room].name);
        printf("%s\n", rooms[current_room].description);
        printf("You can go ");
        for (int i = 0; i < MAX_ROOM_SIZE; i++) {
            if (i!= current_room) {
                printf("%s ", rooms[i].name);
            }
        }
        printf("or (q)uit.\n");

        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "q") == 0) {
            break;
        }

        int next_room = 0;
        for (int i = 0; i < MAX_ROOM_SIZE; i++) {
            if (strcmp(rooms[i].name, input) == 0) {
                next_room = i;
                break;
            }
        }

        current_room = next_room;
    }

    return 0;
}