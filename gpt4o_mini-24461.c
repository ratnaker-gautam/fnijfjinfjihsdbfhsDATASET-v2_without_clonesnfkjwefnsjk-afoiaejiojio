//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GHOSTS 5
#define MAX_ROOMS 10

typedef struct {
    char name[20];
    int scare_level;
} Ghost;

typedef struct {
    char name[20];
    int ghost_count;
    Ghost ghosts[MAX_GHOSTS];
} Room;

void initialize_ghosts(Room *room) {
    const char *ghost_names[] = {"Phantom", "Wraith", "Specter", "Banshee", "Poltergeist"};

    for (int i = 0; i < MAX_GHOSTS; i++) {
        strcpy(room->ghosts[i].name, ghost_names[rand() % 5]);
        room->ghosts[i].scare_level = rand() % 100 + 1; // scare level between 1 and 100
    }
}

void create_room(Room *room, const char *name) {
    strcpy(room->name, name);
    room->ghost_count = MAX_GHOSTS;
    initialize_ghosts(room);
}

void display_room(Room room) {
    printf("Welcome to the %s! There are %d ghosts lurking here:\n", room.name, room.ghost_count);
    for (int i = 0; i < room.ghost_count; i++) {
        printf("  - %s with scare level %d\n", room.ghosts[i].name, room.ghosts[i].scare_level);
    }
}

void play_game() {
    Room rooms[MAX_ROOMS];
    char *room_names[MAX_ROOMS] = {
        "Haunted Living Room",
        "Creepy Basement",
        "Spooky Attic",
        "Dreadful Bathroom",
        "Ghostly Kitchen",
        "Terrifying Hallway",
        "Eerie Library",
        "Sinister Bedroom",
        "Chilling Garage",
        "Wretched Dining Room"
    };

    srand(time(NULL));

    // Create rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        create_room(&rooms[i], room_names[i]);
    }

    int choice = 0;
    while (choice < 1 || choice > MAX_ROOMS) {
        printf("\nEnter a room number to explore (1-%d): ", MAX_ROOMS);
        scanf("%d", &choice);
        if (choice < 1 || choice > MAX_ROOMS) {
            printf("Invalid choice. Please select a valid room number.\n");
        }
    }

    // Display the chosen room
    display_room(rooms[choice - 1]);

    // Introductory message before entering the room
    printf("\nAs you enter the room, you feel a chilling breeze...\n");
    printf("Suddenly, a ghost appears in front of you!\n");

    // Randomly select a ghost from the room
    int ghost_index = rand() % MAX_GHOSTS;
    printf("It's a %s! Scare level: %d\n", rooms[choice - 1].ghosts[ghost_index].name, 
        rooms[choice - 1].ghosts[ghost_index].scare_level);

    // Simulated scare mechanic
    if (rooms[choice - 1].ghosts[ghost_index].scare_level > 50) {
        printf("You scream and run out of the room in terror!\n");
    } else {
        printf("You manage to stand your ground as the ghost floats away...\n");
    }
}

int main() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("This house has been known to host numerous spirits!\n");

    play_game();

    printf("\nThank you for playing! Come back if you dare!\n");
    return 0;
}