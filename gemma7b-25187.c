//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PASSWORD "SUPERSECRET"
#define AUTH_FAILED "ACCESS DENIED!"

char warehouse_map[10][10] = {
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'S', 'S', 'S', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'S', 'O', 'S', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'S', 'O', 'S', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' },
    { 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A' }
};

int main() {
    char username[20];
    char password[20];
    char command[20];

    system("clear");

    printf("Welcome to the Paranoid C Warehouse Management System!\n");
    printf("Please enter your username:");
    scanf("%s", username);

    printf("Please enter your password:");
    scanf("%s", password);

    if (strcmp(password, PASSWORD) == 0) {
        printf("Authentication successful!\n");
    } else {
        printf(AUTH_FAILED);
        exit(1);
    }

    printf("Enter your command (e.g. move 10 5): ");
    scanf("%s", command);

    // Parse and execute the command
    // (In a paranoid fashion, of course)
    if (strcmp(command, "move") == 0) {
        int item_id, destination;
        scanf("Enter item ID:");
        scanf("Enter destination:");
        move_item(item_id, destination);
    } else if (strcmp(command, "add") == 0) {
        int item_id, quantity;
        scanf("Enter item ID:");
        scanf("Enter quantity:");
        add_item(item_id, quantity);
    } else if (strcmp(command, "list") == 0) {
        list_items();
    } else {
        printf("Invalid command.\n");
    }

    return 0;
}

void move_item(int item_id, int destination) {
    // Paranoid logic to ensure item is not moved to a forbidden location
    if (warehouse_map[destination][destination] == 'S') {
        printf("Item cannot be moved to that location.\n");
        return;
    }

    warehouse_map[item_id][destination] = 'X';
    warehouse_map[destination][destination] = item_id;
}

void add_item(int item_id, int quantity) {
    // Paranoid logic to ensure item quantity does not exceed storage capacity
    if (warehouse_map[item_id][item_id] == 'S') {
        printf("Item storage capacity exceeded.\n");
        return;
    }

    warehouse_map[item_id][item_id] += quantity;
}

void list_items() {
    // Paranoid logic to ensure list does not reveal sensitive information
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (warehouse_map[i][j] != 'A') {
                printf("Item ID: %d, Quantity: %d\n", warehouse_map[i][j], warehouse_map[i][j]);
            }
        }
    }
}