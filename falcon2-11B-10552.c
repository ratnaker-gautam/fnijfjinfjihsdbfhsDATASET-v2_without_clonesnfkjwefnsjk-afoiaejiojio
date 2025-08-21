//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_THREADS 5

// Structure for each guest
typedef struct {
    int guest_id;
    char name[50];
    char room_number[10];
} Guest;

// Structure for each room
typedef struct {
    int room_number;
    char name[50];
} Room;

// Function prototypes
void* room_service(void* args);
void* check_in(void* args);
void* check_out(void* args);
void* clean_room(void* args);
void* assign_room(void* args);
void* handle_payment(void* args);
void* display_guest_info(void* args);
void* display_room_info(void* args);
void* display_hotel_info(void* args);

// Main function
int main() {
    Guest guests[MAX_THREADS];
    Room rooms[MAX_THREADS];
    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    // Initialize guest and room data
    for (int i = 0; i < MAX_THREADS; i++) {
        guests[i].guest_id = i + 1;
        strcpy(guests[i].name, "Guest");
        strcpy(guests[i].room_number, "Room");
    }
    for (int i = 0; i < MAX_THREADS; i++) {
        rooms[i].room_number = i + 1;
        strcpy(rooms[i].name, "Room");
    }

    // Initialize threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, room_service, (void*) &guests[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    for (int i = 0; i < MAX_THREADS; i++) {
        free(threads[i]);
    }

    return 0;
}

// Thread function for room service
void* room_service(void* args) {
    Guest* guest = (Guest*) args;
    Room* room = (Room*) malloc(sizeof(Room));

    // Perform room service for the guest
    printf("Room service for guest %d\n", guest->guest_id);
    printf("Room number: %s\n", guest->room_number);
    printf("Name: %s\n", guest->name);

    // Free memory
    free(room);
    return NULL;
}

// Thread function for check-in
void* check_in(void* args) {
    Guest* guest = (Guest*) args;
    Room* room = (Room*) malloc(sizeof(Room));

    // Check in the guest
    printf("Check-in for guest %d\n", guest->guest_id);
    printf("Room number: %s\n", guest->room_number);
    printf("Name: %s\n", guest->name);

    // Free memory
    free(room);
    return NULL;
}

// Thread function for check-out
void* check_out(void* args) {
    Guest* guest = (Guest*) args;
    Room* room = (Room*) malloc(sizeof(Room));

    // Check out the guest
    printf("Check-out for guest %d\n", guest->guest_id);
    printf("Room number: %s\n", guest->room_number);
    printf("Name: %s\n", guest->name);

    // Free memory
    free(room);
    return NULL;
}

// Thread function for cleaning room
void* clean_room(void* args) {
    Room* room = (Room*) args;
    Room* cleaned_room = (Room*) malloc(sizeof(Room));

    // Clean the room
    printf("Cleaning room %s\n", room->name);
    printf("Room number: %s\n", room->room_number);

    // Free memory
    free(cleaned_room);
    return NULL;
}

// Thread function for assigning room
void* assign_room(void* args) {
    Guest* guest = (Guest*) args;
    Room* room = (Room*) malloc(sizeof(Room));

    // Assign a room to the guest
    printf("Assigning room %s to guest %d\n", room->name, guest->guest_id);
    printf("Room number: %s\n", room->room_number);
    printf("Name: %s\n", guest->name);

    // Free memory
    free(room);
    return NULL;
}

// Thread function for handling payment
void* handle_payment(void* args) {
    Guest* guest = (Guest*) args;
    Room* room = (Room*) malloc(sizeof(Room));

    // Handle payment for the guest
    printf("Handling payment for guest %d\n", guest->guest_id);
    printf("Room number: %s\n", guest->room_number);
    printf("Name: %s\n", guest->name);

    // Free memory
    free(room);
    return NULL;
}

// Thread function for displaying guest info
void* display_guest_info(void* args) {
    Guest* guest = (Guest*) args;
    Room* room = (Room*) malloc(sizeof(Room));

    // Display guest information
    printf("Guest info for guest %d\n", guest->guest_id);
    printf("Room number: %s\n", guest->room_number);
    printf("Name: %s\n", guest->name);

    // Free memory
    free(room);
    return NULL;
}

// Thread function for displaying room info
void* display_room_info(void* args) {
    Room* room = (Room*) args;

    // Display room information
    printf("Room info for room %s\n", room->name);
    printf("Room number: %s\n", room->room_number);

    // Free memory
    return NULL;
}

// Thread function for displaying hotel info
void* display_hotel_info(void* args) {
    Room* room = (Room*) args;

    // Display hotel information
    printf("Hotel info\n");
    printf("Number of rooms: %d\n", room->room_number);

    // Free memory
    return NULL;
}