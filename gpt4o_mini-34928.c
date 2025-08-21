//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_ROOMS 3
#define MAX_CMD_LEN 100

// Structure to represent a room
typedef struct {
    char name[20];
    int lights_on; // 1 for ON, 0 for OFF
    pthread_mutex_t lock; // Mutex for thread safety
} Room;

// Global array of rooms
Room rooms[NUM_ROOMS];

// Function to turn on lights in a room
void turn_on_lights(Room *room) {
    pthread_mutex_lock(&room->lock);
    room->lights_on = 1;
    printf("Lights in %s are now ON.\n", room->name);
    pthread_mutex_unlock(&room->lock);
}

// Function to turn off lights in a room
void turn_off_lights(Room *room) {
    pthread_mutex_lock(&room->lock);
    room->lights_on = 0;
    printf("Lights in %s are now OFF.\n", room->name);
    pthread_mutex_unlock(&room->lock);
}

// Function to display the status of all rooms
void display_status() {
    printf("\n---- Room Light Status ----\n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("%s: Lights are %s\n", rooms[i].name, rooms[i].lights_on ? "ON" : "OFF");
    }
    printf("---------------------------\n");
}

// Function to handle commands in a separate thread
void *command_handler(void *arg) {
    char command[MAX_CMD_LEN];
    while (1) {
        printf("Enter command (e.g., 'on living', 'off kitchen', 'status', 'exit'): ");
        fgets(command, MAX_CMD_LEN, stdin);
        
        // Remove newline character from command
        command[strcspn(command, "\n")] = 0;

        if (strncmp(command, "on ", 3) == 0) {
            char *room_name = command + 3;
            for (int i = 0; i < NUM_ROOMS; i++) {
                if (strcmp(rooms[i].name, room_name) == 0) {
                    turn_on_lights(&rooms[i]);
                    break;
                }
            }
        } else if (strncmp(command, "off ", 4) == 0) {
            char *room_name = command + 4;
            for (int i = 0; i < NUM_ROOMS; i++) {
                if (strcmp(rooms[i].name, room_name) == 0) {
                    turn_off_lights(&rooms[i]);
                    break;
                }
            }
        } else if (strcmp(command, "status") == 0) {
            display_status();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the program.\n");
            exit(0);
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
}

int main() {
    // Initializing rooms
    strcpy(rooms[0].name, "living");
    rooms[0].lights_on = 0;
    pthread_mutex_init(&rooms[0].lock, NULL);

    strcpy(rooms[1].name, "kitchen");
    rooms[1].lights_on = 0;
    pthread_mutex_init(&rooms[1].lock, NULL);

    strcpy(rooms[2].name, "bedroom");
    rooms[2].lights_on = 0;
    pthread_mutex_init(&rooms[2].lock, NULL);

    // Creating command handler thread
    pthread_t cmd_thread;
    pthread_create(&cmd_thread, NULL, command_handler, NULL);
    
    // Main thread continues to run
    while (1) {
        sleep(1); // Keep main thread active
    }

    // Cleanup (should never reach here in this program)
    pthread_join(cmd_thread, NULL);
    for (int i = 0; i < NUM_ROOMS; i++) {
        pthread_mutex_destroy(&rooms[i].lock);
    }

    return 0;
}