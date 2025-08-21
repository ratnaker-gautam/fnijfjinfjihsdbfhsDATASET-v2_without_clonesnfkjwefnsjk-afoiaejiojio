//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 20

struct device {
    char name[20];
    int status;
};

struct command {
    char name[20];
    int (*func)(struct device *, void *);
};

void turn_on(struct device *dev, void *arg) {
    printf("Turning on %s\n", dev->name);
    dev->status = 1;
}

void turn_off(struct device *dev, void *arg) {
    printf("Turning off %s\n", dev->name);
    dev->status = 0;
}

int main() {
    struct device devices[MAX_DEVICES];
    struct command commands[MAX_COMMANDS];

    int i, j;
    for (i = 0; i < MAX_DEVICES; i++) {
        strcpy(devices[i].name, "Device");
        devices[i].status = 0;
    }

    for (i = 0; i < MAX_COMMANDS; i++) {
        strcpy(commands[i].name, "Command");
        commands[i].func = turn_on;
    }

    for (i = 0; i < MAX_DEVICES; i++) {
        for (j = 0; j < MAX_COMMANDS; j++) {
            commands[j].func(devices + i, NULL);
        }
    }

    return 0;
}