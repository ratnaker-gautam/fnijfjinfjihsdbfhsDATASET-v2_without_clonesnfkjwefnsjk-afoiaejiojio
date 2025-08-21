//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: happy
#include <stdio.h>
#include <time.h>

typedef struct {
    char name[32];
    int health;
    int attack;
} Entity;

typedef struct {
    char name[32];
    int width;
    int height;
} Room;

typedef struct {
    char name[32];
    int num_rooms;
    Room rooms[10];
} Level;

typedef struct {
    char name[32];
    int num_levels;
    Level levels[10];
} Galaxy;

void generate_galaxy(Galaxy* galaxy) {
    srand(time(NULL));
    strcpy(galaxy->name, "The Milky Way");
    galaxy->num_levels = rand() % 10 + 1;

    for (int i = 0; i < galaxy->num_levels; i++) {
        sprintf(galaxy->levels[i].name, "Level %d", i + 1);
        galaxy->levels[i].num_rooms = rand() % 10 + 1;

        for (int j = 0; j < galaxy->levels[i].num_rooms; j++) {
            sprintf(galaxy->levels[i].rooms[j].name, "Room %d", j + 1);
            galaxy->levels[i].rooms[j].width = rand() % 100 + 1;
            galaxy->levels[i].rooms[j].height = rand() % 100 + 1;
        }
    }
}

void print_galaxy(Galaxy* galaxy) {
    printf("Galaxy: %s\n", galaxy->name);
    printf("Number of levels: %d\n", galaxy->num_levels);

    for (int i = 0; i < galaxy->num_levels; i++) {
        printf("Level: %s\n", galaxy->levels[i].name);
        printf("Number of rooms: %d\n", galaxy->levels[i].num_rooms);

        for (int j = 0; j < galaxy->levels[i].num_rooms; j++) {
            printf("Room: %s\n", galaxy->levels[i].rooms[j].name);
            printf("Width: %d\n", galaxy->levels[i].rooms[j].width);
            printf("Height: %d\n", galaxy->levels[i].rooms[j].height);
        }
    }
}

int main() {
    Galaxy galaxy;
    generate_galaxy(&galaxy);
    print_galaxy(&galaxy);

    return 0;
}