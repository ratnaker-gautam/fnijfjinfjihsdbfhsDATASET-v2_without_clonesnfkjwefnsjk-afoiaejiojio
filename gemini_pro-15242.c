//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: realistic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Define room types
enum room_type {
    KITCHEN,
    BEDROOM,
    BATHROOM,
    LIVING_ROOM
};

// Define appliance types
enum appliance_type {
    LIGHT,
    FAN,
    HEATER,
    AC
};

// Define appliance status
enum appliance_status {
    ON,
    OFF
};

// Define room data structure
struct room {
    char *name;
    enum room_type type;
    struct appliance **appliances;
    int num_appliances;
};

// Define appliance data structure
struct appliance {
    char *name;
    enum appliance_type type;
    enum appliance_status status;
};

// Create a new room
struct room *new_room(char *name, enum room_type type) {
    struct room *room = malloc(sizeof(struct room));
    room->name = name;
    room->type = type;
    room->num_appliances = 0;
    room->appliances = NULL;
    return room;
}

// Add an appliance to a room
void add_appliance(struct room *room, struct appliance *appliance) {
    room->appliances = realloc(room->appliances, (room->num_appliances + 1) * sizeof(struct appliance *));
    room->appliances[room->num_appliances] = appliance;
    room->num_appliances++;
}

// Create a new appliance
struct appliance *new_appliance(char *name, enum appliance_type type) {
    struct appliance *appliance = malloc(sizeof(struct appliance));
    appliance->name = name;
    appliance->type = type;
    appliance->status = OFF;
    return appliance;
}

// Toggle the status of an appliance
void toggle_appliance(struct appliance *appliance) {
    appliance->status = (appliance->status == ON) ? OFF : ON;
}

// Print the status of a room
void print_room(struct room *room) {
    printf("Room: %s\n", room->name);
    for (int i = 0; i < room->num_appliances; i++) {
        struct appliance *appliance = room->appliances[i];
        printf("  Appliance: %s, Status: %s\n", appliance->name, (appliance->status == ON) ? "ON" : "OFF");
    }
}

// Main function
int main() {
    // Create a new home
    struct room *kitchen = new_room("Kitchen", KITCHEN);
    struct room *bedroom = new_room("Bedroom", BEDROOM);
    struct room *bathroom = new_room("Bathroom", BATHROOM);
    struct room *living_room = new_room("Living Room", LIVING_ROOM);

    // Create some appliances
    struct appliance *kitchen_light = new_appliance("Kitchen Light", LIGHT);
    struct appliance *kitchen_fan = new_appliance("Kitchen Fan", FAN);
    struct appliance *bedroom_light = new_appliance("Bedroom Light", LIGHT);
    struct appliance *bedroom_AC = new_appliance("Bedroom AC", AC);
    struct appliance *bathroom_light = new_appliance("Bathroom Light", LIGHT);
    struct appliance *bathroom_heater = new_appliance("Bathroom Heater", HEATER);
    struct appliance *living_room_light = new_appliance("Living Room Light", LIGHT);
    struct appliance *living_room_TV = new_appliance("Living Room TV", AC);

    // Add appliances to rooms
    add_appliance(kitchen, kitchen_light);
    add_appliance(kitchen, kitchen_fan);
    add_appliance(bedroom, bedroom_light);
    add_appliance(bedroom, bedroom_AC);
    add_appliance(bathroom, bathroom_light);
    add_appliance(bathroom, bathroom_heater);
    add_appliance(living_room, living_room_light);
    add_appliance(living_room, living_room_TV);

    // Toggle some appliances
    toggle_appliance(kitchen_light);
    toggle_appliance(bedroom_AC);
    toggle_appliance(bathroom_heater);
    toggle_appliance(living_room_TV);

    // Print the status of each room
    print_room(kitchen);
    print_room(bedroom);
    print_room(bathroom);
    print_room(living_room);

    return 0;
}