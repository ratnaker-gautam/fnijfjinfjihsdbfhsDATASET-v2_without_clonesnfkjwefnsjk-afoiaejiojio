//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_COMMANDS 100
#define MAX_COMMAND_LENGTH 50
#define MAX_ROOMS 10
#define MAX_ROOM_LENGTH 20
#define MAX_DEVICES 50
#define MAX_DEVICE_LENGTH 20

typedef struct {
    char name[MAX_ROOM_LENGTH];
    char light[MAX_DEVICE_LENGTH];
    char fan[MAX_DEVICE_LENGTH];
    char temperature[MAX_DEVICE_LENGTH];
} room;

room rooms[MAX_ROOMS];
int num_rooms;

typedef struct {
    char name[MAX_DEVICE_LENGTH];
    char type[MAX_DEVICE_LENGTH];
    char room_name[MAX_ROOM_LENGTH];
} device;

device devices[MAX_DEVICES];
int num_devices;

char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH];
int num_commands;

void add_room(char* name) {
    int i;
    for(i=0; i<num_rooms; i++) {
        if(strcmp(name, rooms[i].name) == 0) {
            printf("Room already exists.\n");
            return;
        }
    }
    strcpy(rooms[num_rooms].name, name);
    num_rooms++;
}

void add_device(char* name, char* type, char* room_name) {
    int i, j;
    for(i=0; i<num_devices; i++) {
        if(strcmp(name, devices[i].name) == 0) {
            printf("Device already exists.\n");
            return;
        }
    }
    for(j=0; j<num_rooms; j++) {
        if(strcmp(room_name, rooms[j].name) == 0) {
            strcpy(devices[num_devices].room_name, room_name);
            break;
        }
    }
    strcpy(devices[num_devices].name, name);
    strcpy(devices[num_devices].type, type);
    num_devices++;
}

void add_command(char* command) {
    int i;
    for(i=0; i<num_commands; i++) {
        if(strcmp(command, commands[i]) == 0) {
            printf("Command already exists.\n");
            return;
        }
    }
    strcpy(commands[num_commands], command);
    num_commands++;
}

void execute_command(char* command) {
    int i;
    for(i=0; i<num_commands; i++) {
        if(strcmp(command, commands[i]) == 0) {
            printf("Executing command: %s\n", command);
            break;
        }
    }
}

int main() {
    int i, j;
    char command[MAX_COMMAND_LENGTH];

    printf("Smart Home Automation System\n");

    add_room("Living Room");
    add_room("Bedroom");
    add_room("Kitchen");

    add_device("Light", "Light", "Living Room");
    add_device("Fan", "Fan", "Bedroom");
    add_device("Temperature Sensor", "Sensor", "Kitchen");

    add_command("Turn on light");
    add_command("Turn off light");
    add_command("Set fan speed");
    add_command("Set temperature");

    while(1) {
        printf("Enter command: ");
        scanf("%s", command);
        execute_command(command);
    }

    return 0;
}