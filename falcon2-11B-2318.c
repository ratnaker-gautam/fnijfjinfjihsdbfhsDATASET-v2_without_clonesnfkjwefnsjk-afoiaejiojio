//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Create an array of strings for the room descriptions
    char* room_descriptions[] = {
        "You are standing in a dark, damp cave. You can see a dim light in the distance.",
        "You are in a large, open field. In the distance, you can see a small cottage.",
        "You are in a dark, spooky forest. You hear strange noises coming from the trees.",
        "You are in a large, ornate castle. You can hear the sound of a distant battle."
    };
    
    // Create an array of strings for the possible commands
    char* commands[] = {
        "Go north",
        "Go east",
        "Go south",
        "Go west",
        "Look around",
        "Take item",
        "Drop item",
        "Quit"
    };
    
    // Create an array of strings for the item descriptions
    char* item_descriptions[] = {
        "A rusty key",
        "A small bag of gold",
        "A torn map",
        "A glowing crystal"
    };
    
    // Set the current room to the first room
    int current_room = 0;
    
    // Loop forever
    while (1) {
        // Print the current room description
        printf("%s\n", room_descriptions[current_room]);
        
        // Print the current commands
        printf("\nPossible commands: ");
        for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
            printf("%s ", commands[i]);
        }
        printf("\n");
        
        // Print the current item descriptions
        printf("\nItems in room: ");
        for (int i = 0; i < sizeof(item_descriptions) / sizeof(item_descriptions[0]); i++) {
            printf("%s ", item_descriptions[i]);
        }
        printf("\n");
        
        // Get the user's input
        char command[100];
        scanf(" %[^\n]", command);
        
        // Check if the user wants to quit
        if (strcmp(command, "Quit") == 0) {
            break;
        }
        
        // Check if the user entered a valid command
        for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
            if (strcmp(command, commands[i]) == 0) {
                // Check if the user wants to take an item
                if (strcmp(commands[i], "Take item") == 0) {
                    // Randomly select an item from the array
                    int item_index = rand() % sizeof(item_descriptions) / sizeof(item_descriptions[0]);
                    // Print a message and add the item to the player's inventory
                    printf("You take the %s.\n", item_descriptions[item_index]);
                    strcpy(current_room, "You are in a large, ornate castle. You can hear the sound of a distant battle.");
                }
                
                // Check if the user wants to drop an item
                else if (strcmp(commands[i], "Drop item") == 0) {
                    // Get the index of the item in the array
                    int item_index = strcmp(commands[i], "Drop item") - 1;
                    // Print a message and remove the item from the player's inventory
                    printf("You drop the %s.\n", item_descriptions[item_index]);
                    strcpy(current_room, room_descriptions[item_index]);
                }
                
                // Check if the user wants to go in a certain direction
                else if (strcmp(commands[i], "Go north") == 0) {
                    // Check if the player is already in the north room
                    if (current_room == 0) {
                        printf("You cannot go north from here.\n");
                    }
                    // Check if the player is in the south room
                    else if (current_room == 2) {
                        printf("You cannot go north from here.\n");
                    }
                    // Otherwise, update the current room and print a message
                    else {
                        current_room = 0;
                        printf("You go north.\n");
                    }
                }
                
                // Check if the user wants to go in a certain direction
                else if (strcmp(commands[i], "Go east") == 0) {
                    // Check if the player is already in the east room
                    if (current_room == 1) {
                        printf("You cannot go east from here.\n");
                    }
                    // Check if the player is in the west room
                    else if (current_room == 3) {
                        printf("You cannot go east from here.\n");
                    }
                    // Otherwise, update the current room and print a message
                    else {
                        current_room = 1;
                        printf("You go east.\n");
                    }
                }
                
                // Check if the user wants to go in a certain direction
                else if (strcmp(commands[i], "Go south") == 0) {
                    // Check if the player is already in the south room
                    if (current_room == 2) {
                        printf("You cannot go south from here.\n");
                    }
                    // Check if the player is in the north room
                    else if (current_room == 0) {
                        printf("You cannot go south from here.\n");
                    }
                    // Otherwise, update the current room and print a message
                    else {
                        current_room = 2;
                        printf("You go south.\n");
                    }
                }
                
                // Check if the user wants to go in a certain direction
                else if (strcmp(commands[i], "Go west") == 0) {
                    // Check if the player is already in the west room
                    if (current_room == 3) {
                        printf("You cannot go west from here.\n");
                    }
                    // Check if the player is in the east room
                    else if (current_room == 1) {
                        printf("You cannot go west from here.\n");
                    }
                    // Otherwise, update the current room and print a message
                    else {
                        current_room = 3;
                        printf("You go west.\n");
                    }
                }
                
                // Check if the user wants to look around
                else if (strcmp(commands[i], "Look around") == 0) {
                    // Print a message and print the current room description
                    printf("You look around.\n");
                    printf("%s\n", room_descriptions[current_room]);
                }
                
                // Check if the user wants to look at an item
                else if (strcmp(commands[i], "Take item") == 0) {
                    // Print a message and add the item to the player's inventory
                    printf("You take the %s.\n", item_descriptions[i]);
                    strcpy(current_room, "You are in a large, ornate castle. You can hear the sound of a distant battle.");
                }
                
                // Check if the user wants to look at an item
                else if (strcmp(commands[i], "Drop item") == 0) {
                    // Print a message and remove the item from the player's inventory
                    printf("You drop the %s.\n", item_descriptions[i]);
                    strcpy(current_room, room_descriptions[i]);
                }
                
                // Otherwise, print a message
                else {
                    printf("I don't understand that command.\n");
                }
            }
            
            // Otherwise, print a message
            else {
                printf("I don't understand that command.\n");
            }
            
            // Update the player's current room
            strcpy(current_room, room_descriptions[current_room]);
        }
    }
    
    // Exit the program
    return 0;
}