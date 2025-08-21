//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_GHOSTS 3
#define MAX_ITEM 5
#define MAX_ACTION 4

typedef struct {
    char *name;
    int scary_level;
} Ghost;

typedef struct {
    char *name;
    int value;
} Item;

typedef struct {
    char *description;
    Ghost *ghost;
    Item *item;
    int room_id;
} Room;

void initialize_rooms(Room rooms[]) {
    rooms[0] = (Room){"Entrance Hall", NULL, NULL, 0};
    rooms[1] = (Room){"Library", NULL, NULL, 1};
    rooms[2] = (Room){"Dining Room", NULL, NULL, 2};
    rooms[3] = (Room){"Ghostly Gallery", NULL, NULL, 3};
    rooms[4] = (Room){"Abandoned Kitchen", NULL, NULL, 4};
    rooms[5] = (Room){"Secret Chamber", NULL, NULL, 5};
    rooms[6] = (Room){"Haunted Bedroom", NULL, NULL, 6};
    rooms[7] = (Room){"Creepy Basement", NULL, NULL, 7};
    rooms[8] = (Room){"Terrifying Attic", NULL, NULL, 8};
    rooms[9] = (Room){"Exit", NULL, NULL, 9};
}

void initialize_ghosts(Ghost ghosts[]) {
    ghosts[0] = (Ghost){"Henry the Haunting", 5};
    ghosts[1] = (Ghost){"Lurching Laval", 3};
    ghosts[2] = (Ghost){"Gwendolyn the Ghastly", 7};
}

void initialize_items(Item items[]) {
    items[0] = (Item){"Flashlight", 1};
    items[1] = (Item){"Old Key", 2};
    items[2] = (Item){"Ancient Book", 3};
    items[3] = (Item){"Mystic Amulet", 4};
    items[4] = (Item){"Potion of Fearlessness", 5};
}

void place_ghosts(Room rooms[], Ghost ghosts[], int ghost_count) {
    for (int i = 0; i < ghost_count; i++) {
        int room_index = rand() % MAX_ROOMS;
        while (rooms[room_index].ghost != NULL) {
            room_index = rand() % MAX_ROOMS;
        }
        rooms[room_index].ghost = &ghosts[i];
    }
}

void place_items(Room rooms[], Item items[], int item_count) {
    for (int i = 0; i < item_count; i++) {
        int room_index = rand() % MAX_ROOMS;
        while (rooms[room_index].item != NULL) {
            room_index = rand() % MAX_ROOMS;
        }
        rooms[room_index].item = &items[i];
    }
}

void print_room_info(Room *room) {
    printf("You have entered the %s.\n", room->description);
    if (room->ghost != NULL) {
        printf("A scary ghost named %s lurks here at a scary level of %d!\n", room->ghost->name, room->ghost->scary_level);
    } else {
        printf("This room is empty... or is it?\n");
    }
    if (room->item != NULL) {
        printf("You see an item: %s (Value: %d)\n", room->item->name, room->item->value);
    }
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    Ghost ghosts[MAX_GHOSTS];
    Item items[MAX_ITEM];
    int player_room = 0;

    initialize_rooms(rooms);
    initialize_ghosts(ghosts);
    initialize_items(items);

    place_ghosts(rooms, ghosts, MAX_GHOSTS);
    place_items(rooms, items, MAX_ITEM);

    while (1) {
        print_room_info(&rooms[player_room]);
        
        printf("Choose your action:\n");
        printf("1. Move to another room\n");
        printf("2. Check item\n");
        printf("3. Exit game\n");
        printf("Select an action: ");
        
        int action;
        scanf("%d", &action);

        if (action == 3) {
            printf("You have chose to escape the haunted house. Goodbye!\n");
            break;
        } else if (action == 1) {
            printf("Choose your room (0 to %d): ", MAX_ROOMS - 1);
            int new_room;
            scanf("%d", &new_room);
            if (new_room >= 0 && new_room < MAX_ROOMS) {
                player_room = new_room;
            } else {
                printf("Invalid room choice. Try again.\n");
            }
        } else if (action == 2) {
            if (rooms[player_room].item != NULL) {
                printf("You picked up %s!\n", rooms[player_room].item->name);
                rooms[player_room].item = NULL; 
            } else {
                printf("No item to collect here.\n");
            }
        } else {
            printf("Invalid action. Please select again.\n");
        }
        
        sleep(1);
    }

    return 0;
}