//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ROOMS 5
#define BUFFER_SIZE 256

typedef struct {
    char name[50];
    int is_on;
    pthread_mutex_t lock;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void* control_light(void* arg) {
    char* command = (char*) arg;
    char room_name[50];
    char action[10];

    // Parse command
    sscanf(command, "%s %s", room_name, action);
    
    for (int i = 0; i < room_count; i++) {
        pthread_mutex_lock(&rooms[i].lock);
        
        if (strcmp(rooms[i].name, room_name) == 0) {
            if (strcmp(action, "on") == 0) {
                rooms[i].is_on = 1;
                printf("Turning ON the light in %s\n", rooms[i].name);
            } else if (strcmp(action, "off") == 0) {
                rooms[i].is_on = 0;
                printf("Turning OFF the light in %s\n", rooms[i].name);
            } else {
                printf("Invalid action '%s' in room %s\n", action, rooms[i].name);
            }
        }
        
        pthread_mutex_unlock(&rooms[i].lock);
    }
    return NULL;
}

void add_room(const char* name) {
    if (room_count < MAX_ROOMS) {
        strcpy(rooms[room_count].name, name);
        rooms[room_count].is_on = 0; // light is initially OFF
        pthread_mutex_init(&rooms[room_count].lock, NULL);
        room_count++;
    } else {
        printf("Maximum room count reached. Cannot add more rooms.\n");
    }
}

void display_status() {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < room_count; i++) {
        printf("Room: %s | Light: %s\n", 
            rooms[i].name, 
            rooms[i].is_on ? "ON" : "OFF");
    }
    printf("\n");
}

int main() {
    char command[BUFFER_SIZE];

    // Setup rooms
    add_room("LivingRoom");
    add_room("Kitchen");
    add_room("Bedroom");
    add_room("Bathroom");
    add_room("Garage");

    printf("Welcome to Smart Home Light Control!\n");
    printf("Enter commands to control lights (e.g., 'LivingRoom on', 'Kitchen off'). Type 'exit' to quit.\n");

    while (1) {
        display_status();
        printf("Command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        }

        pthread_t tid;
        pthread_create(&tid, NULL, control_light, (void*) strdup(command));
        pthread_detach(tid);  // Detach thread to allow it to run independently
    }

    // Cleanup
    for (int i = 0; i < room_count; i++) {
        pthread_mutex_destroy(&rooms[i].lock);
    }

    printf("Exiting Smart Home Light Control. Goodbye!\n");
    return 0;
}