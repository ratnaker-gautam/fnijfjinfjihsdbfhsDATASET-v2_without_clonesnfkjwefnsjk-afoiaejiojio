//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of rooms in the haunted house
#define MAX_ROOMS 10

// Define the maximum number of items in a room
#define MAX_ITEMS 5

// Define the maximum number of characters in a room name
#define MAX_ROOM_NAME_LEN 20

// Define the maximum number of characters in an item name
#define MAX_ITEM_NAME_LEN 20

// Define the maximum number of characters in a description
#define MAX_DESCRIPTION_LEN 200

// Define the data structure for a room
typedef struct room {
    char name[MAX_ROOM_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    struct item *items[MAX_ITEMS];
    int num_items;
} room;

// Define the data structure for an item
typedef struct item {
    char name[MAX_ITEM_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
} item;

// Define the data structure for the haunted house
typedef struct haunted_house {
    room rooms[MAX_ROOMS];
    int num_rooms;
} haunted_house;

// Create a new haunted house
haunted_house *create_haunted_house() {
    haunted_house *house = malloc(sizeof(haunted_house));
    house->num_rooms = 0;
    return house;
}

// Add a room to the haunted house
void add_room(haunted_house *house, room *room) {
    house->rooms[house->num_rooms] = *room;
    house->num_rooms++;
}

// Add an item to a room
void add_item(room *room, item *item) {
    room->items[room->num_items] = item;
    room->num_items++;
}

// Print the haunted house
void print_haunted_house(haunted_house *house) {
    for (int i = 0; i < house->num_rooms; i++) {
        printf("Room %d: %s\n", i + 1, house->rooms[i].name);
        printf("%s\n", house->rooms[i].description);
        if (house->rooms[i].num_items > 0) {
            printf("Items:\n");
            for (int j = 0; j < house->rooms[i].num_items; j++) {
                printf("- %s: %s\n", house->rooms[i].items[j]->name, house->rooms[i].items[j]->description);
            }
        }
    }
}

// Free the memory allocated for the haunted house
void free_haunted_house(haunted_house *house) {
    for (int i = 0; i < house->num_rooms; i++) {
        for (int j = 0; j < house->rooms[i].num_items; j++) {
            free(house->rooms[i].items[j]);
        }
    }
    free(house);
}

// Create a new room
room *create_room(char *name, char *description) {
    room *room = malloc(sizeof(room));
    strcpy(room->name, name);
    strcpy(room->description, description);
    room->num_items = 0;
    return room;
}

// Create a new item
item *create_item(char *name, char *description) {
    item *item = malloc(sizeof(item));
    strcpy(item->name, name);
    strcpy(item->description, description);
    return item;
}

// Main function
int main() {
    // Create a new haunted house
    haunted_house *house = create_haunted_house();

    // Add some rooms to the haunted house
    room *foyer = create_room("Foyer", "You enter the foyer of a large, old house. The air is cold and musty, and you can hear the wind whistling through the cracks in the windows.");
    add_room(house, foyer);

    room *living_room = create_room("Living Room", "The living room is large and dimly lit. There is a fireplace in the center of the room, and the walls are lined with antique furniture.");
    add_room(house, living_room);

    room *dining_room = create_room("Dining Room", "The dining room is long and narrow. There is a large table in the center of the room, and the walls are covered with paintings of happy people.");
    add_room(house, dining_room);

    room *kitchen = create_room("Kitchen", "The kitchen is small and cluttered. There is a stove, a refrigerator, and a sink. The walls are covered with pots and pans, and there is a strong smell of spices in the air.");
    add_room(house, kitchen);

    room *library = create_room("Library", "The library is large and dark. There are bookshelves lining the walls, and a large desk in the center of the room. The air is filled with the smell of old paper.");
    add_room(house, library);

    room *master_bedroom = create_room("Master Bedroom", "The master bedroom is large and luxurious. There is a king-size bed in the center of the room, and a large dresser and mirror. The walls are painted a soft pink color, and the air is filled with the smell of lavender.");
    add_room(house, master_bedroom);

    room *guest_bedroom = create_room("Guest Bedroom", "The guest bedroom is small and cozy. There is a twin bed in the center of the room, and a small dresser and mirror. The walls are painted a light blue color, and the air is filled with the smell of fresh linens.");
    add_room(house, guest_bedroom);

    room *bathroom = create_room("Bathroom", "The bathroom is small and clean. There is a toilet, a sink, and a bathtub. The walls are tiled, and the air is filled with the smell of fresh flowers.");
    add_room(house, bathroom);

    room *attic = create_room("Attic", "The attic is large and dusty. There are boxes and furniture piled up everywhere. The air is thick with the smell of mothballs.");
    add_room(house, attic);

    room *basement = create_room("Basement", "The basement is dark and damp. There are old tools and machinery lining the walls. The air is filled with the smell of musty earth.");
    add_room(house, basement);

    // Add some items to the rooms
    item *key = create_item("Key", "A small, silver key.");
    add_item(foyer, key);

    item *book = create_item("Book", "A large, leather-bound book.");
    add_item(library, book);

    item *doll = create_item("Doll", "A small, porcelain doll.");
    add_item(guest_bedroom, doll);

    item *candle = create_item("Candle", "A large, white candle.");
    add_item(bathroom, candle);

    item *hammer = create_item("Hammer", "A large, metal hammer.");
    add_item(basement, hammer);

    // Print the haunted house
    print_haunted_house(house);

    // Free the memory allocated for the haunted house
    free_haunted_house(house);

    return 0;
}