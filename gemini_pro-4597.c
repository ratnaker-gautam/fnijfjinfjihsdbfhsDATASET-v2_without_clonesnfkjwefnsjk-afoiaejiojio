//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define MAX_EVENTS 100
#define MAX_RULES 100

typedef struct {
    uint8_t id;
    char *name;
    uint8_t type;
    uint8_t state;
} device_t;

typedef struct {
    uint8_t id;
    char *name;
    uint8_t type;
    uint8_t state;
} event_t;

typedef struct {
    uint8_t id;
    char *name;
    char *condition;
    char *action;
} rule_t;

device_t devices[MAX_DEVICES];
event_t events[MAX_EVENTS];
rule_t rules[MAX_RULES];

uint8_t num_devices = 0;
uint8_t num_events = 0;
uint8_t num_rules = 0;

void add_device(uint8_t id, char *name, uint8_t type, uint8_t state) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Too many devices.\n");
        return;
    }

    devices[num_devices].id = id;
    devices[num_devices].name = strdup(name);
    devices[num_devices].type = type;
    devices[num_devices].state = state;

    num_devices++;
}

void add_event(uint8_t id, char *name, uint8_t type, uint8_t state) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return;
    }

    events[num_events].id = id;
    events[num_events].name = strdup(name);
    events[num_events].type = type;
    events[num_events].state = state;

    num_events++;
}

void add_rule(uint8_t id, char *name, char *condition, char *action) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Too many rules.\n");
        return;
    }

    rules[num_rules].id = id;
    rules[num_rules].name = strdup(name);
    rules[num_rules].condition = strdup(condition);
    rules[num_rules].action = strdup(action);

    num_rules++;
}

void print_devices() {
    printf("Devices:\n");
    for (uint8_t i = 0; i < num_devices; i++) {
        printf("  %d: %s (%d, %d)\n", devices[i].id, devices[i].name, devices[i].type, devices[i].state);
    }
}

void print_events() {
    printf("Events:\n");
    for (uint8_t i = 0; i < num_events; i++) {
        printf("  %d: %s (%d, %d)\n", events[i].id, events[i].name, events[i].type, events[i].state);
    }
}

void print_rules() {
    printf("Rules:\n");
    for (uint8_t i = 0; i < num_rules; i++) {
        printf("  %d: %s (%s, %s)\n", rules[i].id, rules[i].name, rules[i].condition, rules[i].action);
    }
}

int main() {
    // Initialize devices
    add_device(0, "Light 1", 0, 0);
    add_device(1, "Light 2", 0, 0);
    add_device(2, "Door 1", 1, 0);
    add_device(3, "Door 2", 1, 0);

    // Initialize events
    add_event(0, "Motion detected", 2, 0);
    add_event(1, "Door opened", 3, 0);
    add_event(2, "Door closed", 3, 1);

    // Initialize rules
    add_rule(0, "Turn on light 1 when motion detected", "event.type == 2", "device.id == 0 && device.state == 0");
    add_rule(1, "Turn off light 1 when door opened", "event.type == 3 && event.state == 0", "device.id == 0 && device.state == 1");
    add_rule(2, "Turn on light 2 when door closed", "event.type == 3 && event.state == 1", "device.id == 1 && device.state == 0");

    // Main loop
    while (true) {
        // Check for new events
        for (uint8_t i = 0; i < num_events; i++) {
            if (events[i].state == 0) {
                // Event has occurred
                printf("Event occurred: %s\n", events[i].name);

                // Trigger rules
                for (uint8_t j = 0; j < num_rules; j++) {
                    if (strcmp(rules[j].condition, events[i].name) == 0) {
                        // Rule matches event
                        printf("Rule triggered: %s\n", rules[j].name);

                        // Execute action
                        char *action = rules[j].action;
                        char *token = strtok(action, " ");
                        while (token != NULL) {
                            if (strncmp(token, "device.", 7) == 0) {
                                // Device action
                                uint8_t id = atoi(token + 7);
                                char *state = strtok(NULL, " ");
                                uint8_t new_state = atoi(state);

                                devices[id].state = new_state;
                                printf("Device %d state changed to %d\n", id, new_state);
                            } else if (strncmp(token, "event.", 6) == 0) {
                                // Event action
                                uint8_t id = atoi(token + 6);
                                char *state = strtok(NULL, " ");
                                uint8_t new_state = atoi(state);

                                events[id].state = new_state;
                                printf("Event %d state changed to %d\n", id, new_state);
                            } else {
                                // Invalid action
                                printf("Invalid action: %s\n", action);
                            }

                            token = strtok(NULL, " ");
                        }
                    }
                }

                events[i].state = 1;
            }
        }

        // Print device states
        print_devices();

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}