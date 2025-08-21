//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[50];
    int quantity;
};

struct warehouse {
    struct item items[100];
    int num_items;
};

struct warehouse wms;

void add_item(char* name, int quantity) {
    struct item item;
    strcpy(item.name, name);
    item.quantity = quantity;
    wms.items[wms.num_items] = item;
    wms.num_items++;
}

void update_item(char* name, int new_quantity) {
    int index = 0;
    for (; index < wms.num_items; index++) {
        if (strcmp(wms.items[index].name, name) == 0) {
            wms.items[index].quantity = new_quantity;
            break;
        }
    }
}

void get_item(char* name) {
    int index = 0;
    for (; index < wms.num_items; index++) {
        if (strcmp(wms.items[index].name, name) == 0) {
            printf("Name: %s\n", wms.items[index].name);
            printf("Quantity: %d\n", wms.items[index].quantity);
            return;
        }
    }
    printf("Item not found.\n");
}

void process_incoming_shipment(char* name, int quantity) {
    add_item(name, quantity);
}

void process_outgoing_shipment(char* name, int quantity) {
    update_item(name, quantity);
}

int main() {
    printf("Welcome to the WMS!\n");
    printf("Available commands:\n");
    printf("add <item_name> <quantity>\n");
    printf("get <item_name>\n");
    printf("process_incoming_shipment <item_name> <quantity>\n");
    printf("process_outgoing_shipment <item_name> <quantity>\n");

    while (1) {
        char command[100];
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);

        char* token = strtok(command, " ");
        while (token!= NULL) {
            if (strcmp(token, "add") == 0) {
                char name[100];
                int quantity;
                printf("Enter item name: ");
                fgets(name, sizeof(name), stdin);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                add_item(name, quantity);
            } else if (strcmp(token, "get") == 0) {
                char name[100];
                printf("Enter item name: ");
                fgets(name, sizeof(name), stdin);
                get_item(name);
            } else if (strcmp(token, "process_incoming_shipment") == 0) {
                char name[100];
                int quantity;
                printf("Enter item name: ");
                fgets(name, sizeof(name), stdin);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                process_incoming_shipment(name, quantity);
            } else if (strcmp(token, "process_outgoing_shipment") == 0) {
                char name[100];
                int quantity;
                printf("Enter item name: ");
                fgets(name, sizeof(name), stdin);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                process_outgoing_shipment(name, quantity);
            } else {
                printf("Invalid command.\n");
            }

            token = strtok(NULL, " ");
        }
    }

    return 0;
}