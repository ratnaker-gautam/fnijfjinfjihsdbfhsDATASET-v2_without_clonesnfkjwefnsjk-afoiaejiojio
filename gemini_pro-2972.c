//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct device {
    char name[20];
    char type[20];
    char state[20];
    void (*turn_on)(struct device *self);
    void (*turn_off)(struct device *self);
};

struct room {
    char name[20];
    int num_devices;
    struct device *devices[];
};

struct home {
    char name[20];
    int num_rooms;
    struct room *rooms[];
};


static void turn_on_light(struct device *self) {
    printf("%s %s now on\n", self->name, self->type);
    strcpy(self->state, "on");
}

static void turn_off_light(struct device *self) {
    printf("%s %s now off\n", self->name, self->type);
    strcpy(self->state, "off");
}

static void turn_on_fan(struct device *self) {
    printf("%s %s now on\n", self->name, self->type);
    strcpy(self->state, "on");
}

static void turn_off_fan(struct device *self) {
    printf("%s %s now off\n", self->name, self->type);
    strcpy(self->state, "off");
}

void init_home(struct home *self, char *name) {
    strcpy(self->name, name);
    self->num_rooms = 0;
}

void add_room(struct home *self, char *name) {
    struct room *room = malloc(sizeof(struct room));
    strcpy(room->name, name);
    room->num_devices = 0;
    self->rooms[self->num_rooms++] = room;
}

void add_device(struct room *self, char *name, char *type, void (*turn_on)(struct device *self), void (*turn_off)(struct device *self)) {
    struct device *device = malloc(sizeof(struct device));
    strcpy(device->name, name);
    strcpy(device->type, type);
    strcpy(device->state, "off");
    device->turn_on = turn_on;
    device->turn_off = turn_off;
    self->devices[self->num_devices++] = device;
}

void print_home(struct home *self) {
    printf("Home: %s\n", self->name);
    for (int i = 0; i < self->num_rooms; i++) {
        struct room *room = self->rooms[i];
        printf("Room: %s\n", room->name);
        for (int j = 0; j < room->num_devices; j++) {
            struct device *device = room->devices[j];
            printf("Device: %s (%s) %s\n", device->name, device->type, device->state);
        }
    }
}

void control_device(struct home *self, char *room_name, char *device_name, char *action) {
    struct room *room = NULL;
    struct device *device = NULL;
    
    for (int i = 0; i < self->num_rooms; i++) {
        if (strcmp(self->rooms[i]->name, room_name) == 0) {
            room = self->rooms[i];
            break;
        }
    }
    
    if (room == NULL) {
        printf("Room not found\n");
        return;
    }
    
    for (int i = 0; i < room->num_devices; i++) {
        if (strcmp(room->devices[i]->name, device_name) == 0) {
            device = room->devices[i];
            break;
        }
    }
    
    if (device == NULL) {
        printf("Device not found\n");
        return;
    }
    
    if (strcmp(action, "on") == 0) {
        device->turn_on(device);
    } else if (strcmp(action, "off") == 0) {
        device->turn_off(device);
    } else {
        printf("Invalid action\n");
    }
}

int main() {
    signal(SIGPIPE, SIG_IGN);

    struct home home;
    init_home(&home, "My Home");

    add_room(&home, "Living Room");
    add_device(&home.rooms[0], "Light 1", "light", turn_on_light, turn_off_light);
    add_device(&home.rooms[0], "Fan 1", "fan", turn_on_fan, turn_off_fan);

    add_room(&home, "Kitchen");
    add_device(&home.rooms[1], "Light 2", "light", turn_on_light, turn_off_light);

    print_home(&home);

    control_device(&home, "Living Room", "Light 1", "on");
    control_device(&home, "Kitchen", "Light 2", "off");

    print_home(&home);

    return 0;
}