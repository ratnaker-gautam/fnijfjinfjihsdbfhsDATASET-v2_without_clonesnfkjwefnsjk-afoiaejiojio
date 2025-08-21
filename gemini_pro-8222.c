//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#define MAX_ROOM 10

typedef struct room {
    int id;
    int num_doors;
    struct room *doors[MAX_ROOM];
    int visited;
} Room;

typedef struct {
    int num_rooms;
    Room *rooms[MAX_ROOM];
} Dungeon;

void create_dungeon(Dungeon *dungeon) {
    int i, j;
    for (i = 0; i < dungeon->num_rooms; i++) {
        dungeon->rooms[i] = malloc(sizeof(Room));
        dungeon->rooms[i]->id = i;
        dungeon->rooms[i]->num_doors = 0;
        dungeon->rooms[i]->visited = 0;
        for (j = 0; j < MAX_ROOM; j++) {
            dungeon->rooms[i]->doors[j] = NULL;
        }
    }
    // Connect the rooms randomly
    for (i = 0; i < dungeon->num_rooms; i++) {
        int num_doors = rand() % MAX_ROOM;
        for (j = 0; j < num_doors; j++) {
            int door_id = rand() % dungeon->num_rooms;
            if (dungeon->rooms[i]->doors[door_id] == NULL) {
                dungeon->rooms[i]->doors[door_id] = dungeon->rooms[door_id];
                dungeon->rooms[door_id]->doors[i] = dungeon->rooms[i];
            }
        }
    }
}

void print_dungeon(Dungeon *dungeon) {
    int i, j;
    for (i = 0; i < dungeon->num_rooms; i++) {
        printf("Room %d:\n", dungeon->rooms[i]->id);
        printf("\tNumber of doors: %d\n", dungeon->rooms[i]->num_doors);
        printf("\tDoors: ");
        for (j = 0; j < MAX_ROOM; j++) {
            if (dungeon->rooms[i]->doors[j] != NULL) {
                printf("%d ", dungeon->rooms[i]->doors[j]->id);
            }
        }
        printf("\n");
    }
}

void explore_dungeon(Dungeon *dungeon, int start_room_id) {
    Room *current_room = dungeon->rooms[start_room_id];
    current_room->visited = 1;
    printf("Exploring room %d\n", current_room->id);
    int i;
    for (i = 0; i < current_room->num_doors; i++) {
        if (current_room->doors[i]->visited == 0) {
            explore_dungeon(dungeon, current_room->doors[i]->id);
        }
    }
}

int main() {
    Dungeon dungeon;
    dungeon.num_rooms = rand() % MAX_ROOM + 1;
    create_dungeon(&dungeon);
    print_dungeon(&dungeon);
    printf("Exploring the dungeon from room 0\n");
    explore_dungeon(&dungeon, 0);
    return 0;
}