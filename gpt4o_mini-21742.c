//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_BOOKINGS 100

typedef struct {
    int room_number;
    int is_booked;
    char guest_name[50];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int booking_count;
    pthread_mutex_t lock;
} Hotel;

Hotel hotel;

void initialize_hotel() {
    hotel.booking_count = 0;
    pthread_mutex_init(&hotel.lock, NULL);
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel.rooms[i].room_number = i + 1;
        hotel.rooms[i].is_booked = 0;
        strcpy(hotel.rooms[i].guest_name, "");
    }
}

void* book_room(void* arg) {
    char* guest_name = (char*)arg;
    pthread_mutex_lock(&hotel.lock);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel.rooms[i].is_booked) {
            hotel.rooms[i].is_booked = 1;
            strcpy(hotel.rooms[i].guest_name, guest_name);
            hotel.booking_count++;
            printf("Room %d has been booked by %s.\n", hotel.rooms[i].room_number, guest_name);
            pthread_mutex_unlock(&hotel.lock);
            return NULL;
        }
    }
    
    printf("No rooms available for %s!\n", guest_name);
    pthread_mutex_unlock(&hotel.lock);
    return NULL;
}

void* cancel_booking(void* arg) {
    char* guest_name = (char*)arg;
    pthread_mutex_lock(&hotel.lock);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel.rooms[i].is_booked && strcmp(hotel.rooms[i].guest_name, guest_name) == 0) {
            hotel.rooms[i].is_booked = 0;
            strcpy(hotel.rooms[i].guest_name, "");
            hotel.booking_count--;
            printf("%s has canceled booking for Room %d.\n", guest_name, hotel.rooms[i].room_number);
            pthread_mutex_unlock(&hotel.lock);
            return NULL;
        }
    }
    
    printf("No booking found for %s!\n", guest_name);
    pthread_mutex_unlock(&hotel.lock);
    return NULL;
}

void* check_status(void* arg) {
    pthread_mutex_lock(&hotel.lock);
    
    printf("\nCurrent Room Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel.rooms[i].is_booked) {
            printf("Room %d: Booked by %s\n", hotel.rooms[i].room_number, hotel.rooms[i].guest_name);
        } else {
            printf("Room %d: Available\n", hotel.rooms[i].room_number);
        }
    }
    
    printf("Total Bookings: %d\n", hotel.booking_count);
    pthread_mutex_unlock(&hotel.lock);
    return NULL;
}

int main() {
    initialize_hotel();
    
    pthread_t threads[MAX_BOOKINGS];
    const char* guests[] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    int guest_count = sizeof(guests) / sizeof(guests[0]);
    
    // Simulate booking rooms
    for (int i = 0; i < guest_count; i++) {
        pthread_create(&threads[i], NULL, book_room, (void*)guests[i]);
        usleep(500000); // Introduce a delay to simulate real-time booking
    }
    
    // Allow some time for bookings to complete
    sleep(2);
    
    // Check room status
    pthread_create(&threads[guest_count], NULL, check_status, NULL);
    
    // Wait for threads to finish
    for (int i = 0; i < guest_count + 1; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Simulate cancellation
    for (int i = 0; i < guest_count; i++) {
        pthread_create(&threads[i], NULL, cancel_booking, (void*)guests[i]);
        usleep(500000); // Introduce a delay to simulate real-time cancellation
    }
    
    // Allow some time for cancellations to complete
    sleep(2);
    
    // Final check of room status
    pthread_create(&threads[guest_count], NULL, check_status, NULL);
    
    // Wait for threads to finish
    for (int i = 0; i < guest_count + 1; i++) {
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&hotel.lock);
    return 0;
}