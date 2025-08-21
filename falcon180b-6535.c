//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define MAX_ROOMS 10
#define MAX_ROOM_LENGTH 20

typedef struct {
    char name[MAX_ROOM_LENGTH];
    int light_status;
    int temperature;
} room_t;

void execute_command(char* command) {
    printf("Executing command: %s\n", command);
}

void set_room_temperature(int room_index, int temperature) {
    printf("Setting room %d temperature to %d\n", room_index, temperature);
}

void turn_light_on(int room_index) {
    printf("Turning light on in room %d\n", room_index);
}

void turn_light_off(int room_index) {
    printf("Turning light off in room %d\n", room_index);
}

int main() {
    room_t rooms[MAX_ROOMS];
    char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH];
    int num_commands = 0;
    int room_index = 0;

    memset(rooms, 0, sizeof(rooms));
    memset(commands, 0, sizeof(commands));

    // Initialize rooms
    strcpy(rooms[room_index].name, "Living Room");
    rooms[room_index].light_status = 0;
    rooms[room_index].temperature = 70;
    room_index++;

    strcpy(rooms[room_index].name, "Bedroom");
    rooms[room_index].light_status = 0;
    rooms[room_index].temperature = 65;
    room_index++;

    // Add commands
    strcpy(commands[num_commands], "Turn on living room light");
    num_commands++;

    strcpy(commands[num_commands], "Set living room temperature to 72");
    num_commands++;

    strcpy(commands[num_commands], "Turn off bedroom light");
    num_commands++;

    strcpy(commands[num_commands], "Set bedroom temperature to 68");
    num_commands++;

    // Execute commands
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i], "Turn on living room light") == 0) {
            turn_light_on(0);
        } else if (strcmp(commands[i], "Set living room temperature to 72") == 0) {
            set_room_temperature(0, 72);
        } else if (strcmp(commands[i], "Turn off bedroom light") == 0) {
            turn_light_off(1);
        } else if (strcmp(commands[i], "Set bedroom temperature to 68") == 0) {
            set_room_temperature(1, 68);
        } else {
            printf("Invalid command: %s\n", commands[i]);
        }
    }

    return 0;
}