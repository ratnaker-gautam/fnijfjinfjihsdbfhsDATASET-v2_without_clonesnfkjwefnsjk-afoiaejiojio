//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define TOTAL_ROOMS 10
#define NAME_LENGTH 50

// Room structure
typedef struct Room {
    int room_number;
    int is_available;
    char customer_name[NAME_LENGTH];
} Room;

// Hotel structure
typedef struct Hotel {
    Room rooms[TOTAL_ROOMS];
    pthread_mutex_t lock;
} Hotel;

Hotel hotel;

// Initialize hotel rooms
void initialize_hotel() {
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        hotel.rooms[i].room_number = i + 1;
        hotel.rooms[i].is_available = 1; // all rooms are initially available
        strcpy(hotel.rooms[i].customer_name, "None");
    }
    pthread_mutex_init(&hotel.lock, NULL);
}

// Function to book a room
void* book_room(void* arg) {
    char* customer_name = (char*)arg;
    
    pthread_mutex_lock(&hotel.lock);
    
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (hotel.rooms[i].is_available) {
            hotel.rooms[i].is_available = 0; // Mark room as booked
            strcpy(hotel.rooms[i].customer_name, customer_name);
            printf("Room %d booked for %s\n", hotel.rooms[i].room_number, customer_name);
            break;
        }
    }

    pthread_mutex_unlock(&hotel.lock);
    return NULL;
}

// Function to check availability of rooms
void* check_availability(void* arg) {
    pthread_mutex_lock(&hotel.lock);
    printf("Checking room availability:\n");
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (hotel.rooms[i].is_available) {
            printf("Room %d is available\n", hotel.rooms[i].room_number);
        }
    }
    pthread_mutex_unlock(&hotel.lock);
    return NULL;
}

// Main function
int main() {
    pthread_t threads[15];
    char* customer_names[] = {
        "Alice", "Bob", "Charlie", "David", "Eva", 
        "Frank", "Grace", "Hannah", "Ian", "Jack", 
        "Kelly", "Louis", "Mona", "Nina", "Oscar"
    };

    initialize_hotel();

    // Create threads for booking rooms
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, book_room, (void*)customer_names[i]);
    }

    // Create a couple of threads for checking availability
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i + 10], NULL, check_availability, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 15; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&hotel.lock);
    printf("Hotel operations completed.\n");
    return 0;
}