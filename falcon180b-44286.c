//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 20
#define MAX_SCHEDULES 50

typedef struct {
    char device_name[50];
    char command[50];
} command_t;

typedef struct {
    char device_name[50];
    char command[50];
    time_t schedule_time;
} schedule_t;

command_t commands[MAX_COMMANDS];
int num_commands = 0;

schedule_t schedules[MAX_SCHEDULES];
int num_schedules = 0;

void add_command(char *device_name, char *command) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    strcpy(commands[num_commands].device_name, device_name);
    strcpy(commands[num_commands].command, command);

    num_commands++;
}

void add_schedule(char *device_name, char *command, time_t schedule_time) {
    if (num_schedules >= MAX_SCHEDULES) {
        printf("Error: Maximum number of schedules reached.\n");
        return;
    }

    strcpy(schedules[num_schedules].device_name, device_name);
    strcpy(schedules[num_schedules].command, command);
    schedules[num_schedules].schedule_time = schedule_time;

    num_schedules++;
}

void execute_command(char *device_name, char *command) {
    printf("Executing command for %s: %s\n", device_name, command);
}

void execute_schedule() {
    time_t current_time = time(NULL);

    for (int i = 0; i < num_schedules; i++) {
        if (schedules[i].schedule_time == current_time) {
            execute_command(schedules[i].device_name, schedules[i].command);
        }
    }
}

int main() {
    add_command("Living Room", "Turn on lights");
    add_command("Bedroom", "Close curtains");
    add_schedule("Living Room", "Turn off lights", 22 * 60 + 30);

    execute_command("Living Room", "Turn on lights");
    execute_schedule();

    return 0;
}