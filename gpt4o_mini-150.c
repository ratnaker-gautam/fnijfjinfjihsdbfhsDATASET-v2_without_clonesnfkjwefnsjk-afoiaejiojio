//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5
#define MAX_ROOMS 10

typedef struct {
    char *name;
    int spookiness;
} Ghost;

typedef struct {
    char *description;
    Ghost *inhabitant;
} Room;

void initialize_rooms(Room rooms[]) {
    rooms[0].description = "A dimly lit hallway, with shadows playing tricks on your eyes.";
    rooms[0].inhabitant = NULL;

    rooms[1].description = "A dusty old library, filled with forgotten tomes.";
    rooms[1].inhabitant = NULL;

    rooms[2].description = "A sinister kitchen, with rusted knives hanging ominously.";
    rooms[2].inhabitant = NULL;

    rooms[3].description = "A musty bedroom, where whispers echo in the night.";
    rooms[3].inhabitant = NULL;

    rooms[4].description = "A creepy basement, where the floor creaks beneath your feet.";
    rooms[4].inhabitant = NULL;

    rooms[5].description = "An eerie bathroom, with foggy mirrors and a slow dripping tap.";
    rooms[5].inhabitant = NULL;

    rooms[6].description = "An abandoned attic, filled with cobwebs and old forgotten memories.";
    rooms[6].inhabitant = NULL;

    rooms[7].description = "A spooky garden, where the wind howls through the withered plants.";
    rooms[7].inhabitant = NULL;

    rooms[8].description = "A chilling parlor, where the air feels heavy with dread.";
    rooms[8].inhabitant = NULL;

    rooms[9].description = "A haunted stairwell, leading to the unknown above.";
    rooms[9].inhabitant = NULL;
}

void initialize_ghosts(Ghost ghosts[]) {
    ghosts[0].name = "Wandering Spirit";
    ghosts[0].spookiness = rand() % 10;

    ghosts[1].name = "Cursed Soul";
    ghosts[1].spookiness = rand() % 10;

    ghosts[2].name = "Restless Entity";
    ghosts[2].spookiness = rand() % 10;

    ghosts[3].name = "Phantom Presence";
    ghosts[3].spookiness = rand() % 10;

    ghosts[4].name = "Sinister Apparition";
    ghosts[4].spookiness = rand() % 10;
}

void populate_rooms_with_ghosts(Room rooms[], Ghost ghosts[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rand() % 2 == 0) {  // 50% chance of ghost in the room
            rooms[i].inhabitant = &ghosts[rand() % MAX_GHOSTS];
        }
    }
}

void explore_room(Room rooms[], int index) {
    printf("You enter: %s\n", rooms[index].description);
    if (rooms[index].inhabitant != NULL) {
        printf("A ghost appears! It's the %s with spookiness level %d.\n", 
               rooms[index].inhabitant->name, 
               rooms[index].inhabitant->spookiness);
    } else {
        printf("The room is empty. Nothing to haunt you here...\n");
    }
}

int main() {
    srand(time(NULL));
    
    Room rooms[MAX_ROOMS];
    Ghost ghosts[MAX_GHOSTS];

    initialize_rooms(rooms);
    initialize_ghosts(ghosts);
    populate_rooms_with_ghosts(rooms, ghosts);

    int choice;
    do {
        printf("Select a room to explore (0 to 9), or -1 to quit: ");
        scanf("%d", &choice);

        if (choice >= 0 && choice < MAX_ROOMS) {
            explore_room(rooms, choice);
        } else if (choice != -1) {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != -1);

    printf("Thanks for exploring the haunted house! Try not to linger too long...\n");
    return 0;
}