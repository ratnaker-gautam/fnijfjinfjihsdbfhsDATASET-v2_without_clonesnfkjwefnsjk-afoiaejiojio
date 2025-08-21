//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_COMMANDS 10

typedef struct {
    char command[100];
    int (*func)(void *arg);
    void *arg;
} command_t;

void *execute_command(void *arg) {
    command_t *command = (command_t *) arg;
    command->func(command->arg);
    return NULL;
}

int turn_on_light(void *arg) {
    printf("Turning on the light\n");
    return 0;
}

int turn_off_light(void *arg) {
    printf("Turning off the light\n");
    return 0;
}

int adjust_thermostat(void *arg) {
    printf("Adjusting thermostat\n");
    return 0;
}

int main() {
    pthread_t threads[MAX_COMMANDS];
    command_t commands[MAX_COMMANDS];

    strcpy(commands[0].command, "turn on light");
    commands[0].func = turn_on_light;
    commands[0].arg = NULL;

    strcpy(commands[1].command, "turn off light");
    commands[1].func = turn_off_light;
    commands[1].arg = NULL;

    strcpy(commands[2].command, "adjust thermostat");
    commands[2].func = adjust_thermostat;
    commands[2].arg = NULL;

    int i;
    for (i = 0; i < MAX_COMMANDS; i++) {
        pthread_create(&threads[i], NULL, execute_command, &commands[i]);
    }

    for (i = 0; i < MAX_COMMANDS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}