//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ROOMS 5
#define MAX_NAME_LEN 30
#define MAX_DESCRIPTION_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int visited;
} Room;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].name, "The Entrance Hall");
    strcpy(rooms[0].description, "A dark and dusty hall with an eerie silence hanging in the air. A grand staircase leads up.");
    rooms[0].visited = 0;

    strcpy(rooms[1].name, "The Library");
    strcpy(rooms[1].description, "Walls lined with shelves full of ancient books. A faint whisper fills the air as if the books are sharing their stories.");
    rooms[1].visited = 0;

    strcpy(rooms[2].name, "The Dining Room");
    strcpy(rooms[2].description, "A long table sits in the center, adorned with a dusty, broken chandelier overhead. The scent of decayed food lingers.");
    rooms[2].visited = 0;

    strcpy(rooms[3].name, "The Laboratory");
    strcpy(rooms[3].description, "Beakers, flasks, and strange apparatus clutter the tables. A chilling aura surrounds the room like a pending experiment.");
    rooms[3].visited = 0;

    strcpy(rooms[4].name, "The Attic");
    strcpy(rooms[4].description, "A dimly lit, cobweb-filled space where forgotten things from the past lay in silence. Odd noises can be heard from the shadows.");
    rooms[4].visited = 0;
}

void print_room_description(Room room) {
    printf("\n--- %s ---\n", room.name);
    printf("%s\n", room.description);
}

void investigate_room(Room room) {
    if (!room.visited) {
        printf("You investigate the room...\n");
        room.visited = 1;

        // Let's add an element of surprise
        srand(time(0));
        int surprise = rand() % 3;
        if (surprise == 0) {
            printf("You discover an old diary hidden under the floorboards! Secrets unfold...\n");
        } else if (surprise == 1) {
            printf("A cold breeze sweeps through the room, as if someone has just passed by...\n");
        } else {
            printf("An ominous shadow darts past you, leaving you with goosebumps.\n");
        }
    } else {
        printf("You have already investigated this room. Perhaps there's more to find?\n");
    }
}

int main() {
    Room hauntedHouse[NUM_ROOMS];
    initialize_rooms(hauntedHouse);

    int choice;
    int playing = 1;
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are to embody the genius of Sherlock Holmes as you explore the eerie rooms.\n\n");

    while (playing) {
        printf("You are in a chilling house with the following rooms to explore:\n");
        for (int i = 0; i < NUM_ROOMS; i++) {
            printf("%d. %s\n", i + 1, hauntedHouse[i].name);
        }
        printf("%d. Exit the haunted house\n", NUM_ROOMS + 1);
        
        printf("Choose the room to explore (1-%d): ", NUM_ROOMS + 1);
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= NUM_ROOMS) {
            print_room_description(hauntedHouse[choice - 1]);
            investigate_room(hauntedHouse[choice - 1]);
        } else if (choice == NUM_ROOMS + 1) {
            printf("You have decided to leave the haunted house. Wisdom prevails today.\n");
            playing = 0;
        } else {
            printf("Invalid choice! Please select a valid room or exit.\n");
        }
        
        printf("\n");
    }

    printf("Thank you for playing our Haunted House Simulator!\n");
    return 0;
}