//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10

typedef struct device {
    char name[32];
    int type;
    int state;
} device;

typedef struct {
    char name[32];
    int num_devices;
    device devices[MAX_DEVICES];
} room;

typedef struct {
    char name[32];
    int num_rooms;
    room rooms[MAX_DEVICES];
} house;

house my_house;

void print_house(house *house) {
    printf("House: %s\n", house->name);
    for (int i = 0; i < house->num_rooms; i++) {
        printf("  Room: %s\n", house->rooms[i].name);
        for (int j = 0; j < house->rooms[i].num_devices; j++) {
            printf("    Device: %s (%s, %s)\n", house->rooms[i].devices[j].name,
                   house->rooms[i].devices[j].type == 0 ? "light" : "outlet",
                   house->rooms[i].devices[j].state == 0 ? "off" : "on");
        }
    }
}

void add_device(house *house, char *room_name, char *device_name, int type) {
    int room_index = -1;
    for (int i = 0; i < house->num_rooms; i++) {
        if (strcmp(house->rooms[i].name, room_name) == 0) {
            room_index = i;
            break;
        }
    }

    if (room_index == -1) {
        printf("Room %s not found.\n", room_name);
        return;
    }

    if (house->rooms[room_index].num_devices >= MAX_DEVICES) {
        printf("Room %s is full.\n", room_name);
        return;
    }

    strcpy(house->rooms[room_index].devices[house->rooms[room_index].num_devices].name, device_name);
    house->rooms[room_index].devices[house->rooms[room_index].num_devices].type = type;
    house->rooms[room_index].devices[house->rooms[room_index].num_devices].state = 0;
    house->rooms[room_index].num_devices++;
}

void remove_device(house *house, char *room_name, char *device_name) {
    int room_index = -1;
    for (int i = 0; i < house->num_rooms; i++) {
        if (strcmp(house->rooms[i].name, room_name) == 0) {
            room_index = i;
            break;
        }
    }

    if (room_index == -1) {
        printf("Room %s not found.\n", room_name);
        return;
    }

    int device_index = -1;
    for (int i = 0; i < house->rooms[room_index].num_devices; i++) {
        if (strcmp(house->rooms[room_index].devices[i].name, device_name) == 0) {
            device_index = i;
            break;
        }
    }

    if (device_index == -1) {
        printf("Device %s not found.\n", device_name);
        return;
    }

    for (int i = device_index; i < house->rooms[room_index].num_devices - 1; i++) {
        house->rooms[room_index].devices[i] = house->rooms[room_index].devices[i + 1];
    }

    house->rooms[room_index].num_devices--;
}

void toggle_device(house *house, char *room_name, char *device_name) {
    int room_index = -1;
    for (int i = 0; i < house->num_rooms; i++) {
        if (strcmp(house->rooms[i].name, room_name) == 0) {
            room_index = i;
            break;
        }
    }

    if (room_index == -1) {
        printf("Room %s not found.\n", room_name);
        return;
    }

    int device_index = -1;
    for (int i = 0; i < house->rooms[room_index].num_devices; i++) {
        if (strcmp(house->rooms[room_index].devices[i].name, device_name) == 0) {
            device_index = i;
            break;
        }
    }

    if (device_index == -1) {
        printf("Device %s not found.\n", device_name);
        return;
    }

    house->rooms[room_index].devices[device_index].state = !house->rooms[room_index].devices[device_index].state;
}

int main() {
    strcpy(my_house.name, "My House");

    add_device(&my_house, "Living Room", "Lamp", 0);
    add_device(&my_house, "Living Room", "TV", 0);
    add_device(&my_house, "Kitchen", "Coffee Maker", 1);
    add_device(&my_house, "Kitchen", "Microwave", 1);
    add_device(&my_house, "Bedroom", "Light", 0);
    add_device(&my_house, "Bedroom", "Fan", 1);
    add_device(&my_house, "Bathroom", "Light", 0);
    add_device(&my_house, "Bathroom", "Heater", 1);

    print_house(&my_house);

    toggle_device(&my_house, "Living Room", "Lamp");
    toggle_device(&my_house, "Kitchen", "Coffee Maker");
    toggle_device(&my_house, "Bedroom", "Fan");

    print_house(&my_house);

    remove_device(&my_house, "Living Room", "TV");
    remove_device(&my_house, "Kitchen", "Microwave");

    print_house(&my_house);

    return 0;
}