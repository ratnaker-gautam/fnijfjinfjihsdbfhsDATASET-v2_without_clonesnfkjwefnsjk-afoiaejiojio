//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char *name;
    char *description;
    int has_item;
} Room;

typedef struct {
    char *name;
    char *description;
} Item;

// Function prototypes
void initialize_rooms(Room rooms[]);
void initialize_items(Item items[]);
void display_room(Room room);
int encounter_event(void);
void play_game(Room rooms[], Item items[]);

int main() {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];

    // Initialize the game
    initialize_rooms(rooms);
    initialize_items(items);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Survive as you explore the creepy rooms...\n\n");

    // Start the game
    play_game(rooms, items);
    return 0;
}

void initialize_rooms(Room rooms[]) {
    rooms[0] = (Room){"Living Room", "A dimly lit room filled with old furniture, shadows lurk in the corners.", 1};
    rooms[1] = (Room){"Kitchen", "The kitchen is chillingly cold, with a lingering smell of something rotten.", 0};
    rooms[2] = (Room){"Basement", "A dark, eerie basement, you can hear whispers echoing.", 1};
    rooms[3] = (Room){"Attic", "The attic creaks under your weight, cobwebs hang thick in the air.", 1};
    rooms[4] = (Room){"Bathroom", "Broken mirrors reflect strange images. Is that a figure standing behind you?", 0};
}

void initialize_items(Item items[]) {
    items[0] = (Item){"Old Key", "A rusty key that might unlock a hidden door."};
    items[1] = (Item){"Flashlight", "A weak flashlight that flickers, possibly illuminating your path."};
    items[2] = (Item){"Talisman", "An ancient talisman that claims to ward off evil spirits."};
}

void display_room(Room room) {
    printf("You enter the %s.\n", room.name);
    printf("%s\n", room.description);
    if (room.has_item) {
        printf("There is an item here!\n");
    }
    printf("\n");
}

int encounter_event(void) {
    srand(time(NULL));
    return rand() % 3; // 0 = nothing, 1 = ghost, 2 = trap
}

void play_game(Room rooms[], Item items[]) {
    int current_room = 0;
    int game_running = 1;
    int collected_items = 0;
    int event_outcome;

    while (game_running) {
        display_room(rooms[current_room]);

        // Check for encounters
        event_outcome = encounter_event();
        if (event_outcome == 1) {
            printf("A ghost appears! You shiver in fear!\n");
            if (collected_items > 0) {
                printf("You use your talisman to scare it away!\n");
                collected_items--;
            } else {
                printf("You have no means to defend yourself! Game over.\n");
                break;
            }
        } else if (event_outcome == 2) {
            printf("You stepped into a trap! Game over.\n");
            break;
        }

        // Check if you can collect an item
        if (rooms[current_room].has_item) {
            printf("You found a %s!\n", items[collected_items].name);
            collected_items++;
            rooms[current_room].has_item = 0; // Item has been collected
        }

        // Move to the next room
        if (current_room < MAX_ROOMS - 1) {
            printf("You can move to the next room or explore this one some more.\n");
            current_room++;
        } else {
            printf("You've explored all rooms!\n");
            game_running = 0; // End game
        }

        printf("Press Enter to continue...\n");
        getchar(); 
    }
    printf("Thank you for playing the Haunted House Simulator!\n");
}