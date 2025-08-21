//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define NAME_LENGTH 30

typedef struct Device {
    char name[NAME_LENGTH];
    struct Device *next;
} Device;

typedef struct Network {
    Device *head;
} Network;

void init_network(Network *network) {
    network->head = NULL;
}

Device* create_device(const char *name) {
    Device *new_device = (Device *)malloc(sizeof(Device));
    if (!new_device) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    strncpy(new_device->name, name, NAME_LENGTH);
    new_device->next = NULL;
    return new_device;
}

void add_device(Network *network, const char *name) {
    Device *new_device = create_device(name);
    if (!network->head) {
        network->head = new_device;
    } else {
        Device *current = network->head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_device;
    }
    printf("Surprisingly added device: %s\n", name);
}

void display_network(Network *network) {
    if (!network->head) {
        printf("Whoa! There's no device in the network yet!\n");
        return;
    }
    printf("Here's your network topology:\n");
    Device *current = network->head;
    while (current) {
        printf("- Device: %s\n", current->name);
        current = current->next;
    }
}

void connect_devices(Network *network, const char *name1, const char *name2) {
    Device *device1 = NULL, *device2 = NULL;
    Device *current = network->head;

    while (current) {
        if (strcmp(current->name, name1) == 0) {
            device1 = current;
        }
        if (strcmp(current->name, name2) == 0) {
            device2 = current;
        }
        current = current->next;
    }

    if (device1 && device2) {
        printf("Connecting %s and %s... What an unexpected connection!\n", device1->name, device2->name);
    } else {
        if (!device1) {
            printf("Could not find device %s to connect! What a bummer!\n", name1);
        }
        if (!device2) {
            printf("Could not find device %s to connect! So sad!\n", name2);
        }
    }
}

void free_network(Network *network) {
    Device *current = network->head;
    Device *temp;
    while (current) {
        temp = current;
        current = current->next;
        free(temp);
    }
    network->head = NULL;
    printf("All devices have been freed! What a clean network!\n");
}

int main() {
    Network my_network;
    init_network(&my_network);
    char command[100];
    char name1[NAME_LENGTH], name2[NAME_LENGTH];

    while (1) {
        printf("\n> Enter command (add <name>, connect <name1> <name2>, display, exit): ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "add ", 4) == 0) {
            char *name = command + 4;
            name[strcspn(name, "\n")] = 0; // Remove newline
            add_device(&my_network, name);
        } else if (strncmp(command, "connect ", 8) == 0) {
            sscanf(command + 8, "%s %s", name1, name2);
            connect_devices(&my_network, name1, name2);
        } else if (strcmp(command, "display\n") == 0) {
            display_network(&my_network);
        } else if (strcmp(command, "exit\n") == 0) {
            break;
        } else {
            printf("Hmm, I didn't quite understand that command!\n");
        }
    }

    free_network(&my_network);
    return 0;
}