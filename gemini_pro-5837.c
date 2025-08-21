//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Hotel structure
typedef struct hotel {
    char name[50];
    int num_rooms;
    int num_occupied;
    int num_available;
    pthread_mutex_t lock;
} hotel_t;

// Guest structure
typedef struct guest {
    char name[50];
    int room_number;
    hotel_t *hotel;
} guest_t;

// Thread function for guest
void *guest_thread(void *arg) {
    guest_t *guest = (guest_t *)arg;

    // Acquire lock on hotel
    pthread_mutex_lock(&guest->hotel->lock);

    // Check if there are available rooms
    if (guest->hotel->num_available > 0) {
        // Assign guest to a room
        guest->room_number = guest->hotel->num_occupied + 1;
        guest->hotel->num_occupied++;
        guest->hotel->num_available--;

        printf("%s checked into room %d at %s.\n", guest->name, guest->room_number, guest->hotel->name);
    } else {
        // No rooms available
        printf("%s was unable to check into %s because there are no available rooms.\n", guest->name, guest->hotel->name);
    }

    // Release lock on hotel
    pthread_mutex_unlock(&guest->hotel->lock);

    return NULL;
}

int main() {
    // Create hotel
    hotel_t hotel = {
        .name = "Grand Hotel",
        .num_rooms = 100,
        .num_occupied = 0,
        .num_available = 100
    };

    // Initialize mutex
    pthread_mutex_init(&hotel.lock, NULL);

    // Create guests
    guest_t guests[] = {
        { .name = "John Doe" },
        { .name = "Jane Doe" },
        { .name = "Michael Smith" },
        { .name = "Mary Johnson" },
        { .name = "Robert Brown" }
    };

    // Create threads for guests
    pthread_t threads[5];
    for (int i = 0; i < 5; i++) {
        guests[i].hotel = &hotel;
        pthread_create(&threads[i], NULL, guest_thread, &guests[i]);
    }

    // Join threads
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&hotel.lock);

    return 0;
}