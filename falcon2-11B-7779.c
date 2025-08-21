//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Room description
    char* room_desc = "You find yourself in a dark, damp cave. The only source of light comes from the torch you're holding. You can see a tunnel to your left and right, leading further into the cave.";
    
    // Variables for player position and inventory
    char* position = "left";
    char* inventory[5];
    int inventory_count = 0;
    
    // Function to print room description
    void print_room_desc() {
        printf("%s\n", room_desc);
    }
    
    // Function to move player
    void move(char* direction) {
        switch (direction[0]) {
            case 'l':
                position = "left";
                break;
            case 'r':
                position = "right";
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }
    }
    
    // Function to add item to inventory
    void add_item(char* item) {
        inventory[inventory_count++] = item;
    }
    
    // Function to remove item from inventory
    void remove_item(int index) {
        if (index >= 0 && index < inventory_count) {
            inventory[index] = NULL;
            inventory_count--;
        } else {
            printf("Invalid index.\n");
        }
    }
    
    // Main loop
    while (1) {
        // Print room description
        print_room_desc();
        
        // Get player input
        char* input;
        printf("> ");
        fgets(input, 100, stdin);
        
        // Process player input
        char* token;
        char* command = strtok(input, " ");
        char* arg;
        
        // Move player
        if (strcmp(command, "go") == 0) {
            token = strtok(NULL, " ");
            move(token);
        }
        
        // Add item to inventory
        if (strcmp(command, "pickup") == 0) {
            token = strtok(NULL, " ");
            add_item(token);
        }
        
        // Remove item from inventory
        if (strcmp(command, "drop") == 0) {
            token = strtok(NULL, " ");
            remove_item(atoi(token));
        }
        
        // Print inventory
        if (strcmp(command, "inventory") == 0) {
            for (int i = 0; i < inventory_count; i++) {
                if (inventory[i]) {
                    printf("%s\n", inventory[i]);
                }
            }
        }
        
        // Print help message
        if (strcmp(command, "help") == 0) {
            printf("Valid commands:\n");
            printf("go <left/right>\n");
            printf("pickup <item>\n");
            printf("drop <index>\n");
            printf("inventory\n");
            printf("help\n");
        }
        
        // Print error message
        else {
            printf("Invalid command.\n");
        }
    }
    
    return 0;
}