//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 50
#define MAX_SCENES 100
#define MAX_SCENE_LENGTH 50
#define MAX_DEVICES 100
#define MAX_DEVICE_LENGTH 50
#define MAX_ROOMS 100
#define MAX_ROOM_LENGTH 50

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    char scene[MAX_SCENE_LENGTH];
    char device[MAX_DEVICE_LENGTH];
    char room[MAX_ROOM_LENGTH];
} command_t;

typedef struct {
    char name[MAX_SCENE_LENGTH];
    int command_index;
} scene_t;

typedef struct {
    char name[MAX_DEVICE_LENGTH];
    int on_command_index;
    int off_command_index;
} device_t;

typedef struct {
    char name[MAX_ROOM_LENGTH];
    int scene_index;
} room_t;

command_t commands[MAX_COMMANDS];
scene_t scenes[MAX_SCENES];
device_t devices[MAX_DEVICES];
room_t rooms[MAX_ROOMS];

int num_commands = 0;
int num_scenes = 0;
int num_devices = 0;
int num_rooms = 0;

void add_command() {
    num_commands++;
}

void add_scene() {
    num_scenes++;
}

void add_device() {
    num_devices++;
}

void add_room() {
    num_rooms++;
}

int main() {
    add_command();
    add_scene();
    add_device();
    add_room();

    return 0;
}