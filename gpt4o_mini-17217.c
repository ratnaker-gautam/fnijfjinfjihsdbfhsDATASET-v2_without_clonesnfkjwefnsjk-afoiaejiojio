//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_CAPACITY 2

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[50];
} Room;

Room rooms[MAX_ROOMS];
pthread_mutex_t lock;

void initRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
    }
}

void* bookRoom(void* arg) {
    char* guestName = (char*)arg;
    int booked = 0;

    pthread_mutex_lock(&lock);
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 0) {
            rooms[i].isBooked = 1;
            strcpy(rooms[i].guestName, guestName);
            printf("Room %d booked for %s.\n", rooms[i].roomNumber, guestName);
            booked = 1;
            break;
        }
    }
    pthread_mutex_unlock(&lock);

    if (!booked) {
        printf("No rooms available for %s.\n", guestName);
    }
    
    return NULL;
}

void* checkOut(void* arg) {
    char* guestName = (char*)arg;
    int found = 0;

    pthread_mutex_lock(&lock);
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 1 && strcmp(rooms[i].guestName, guestName) == 0) {
            rooms[i].isBooked = 0;
            printf("%s checked out from room %d.\n", guestName, rooms[i].roomNumber);
            found = 1;
            break;
        }
    }
    pthread_mutex_unlock(&lock);

    if (!found) {
        printf("%s has no booking.\n", guestName);
    }
    
    return NULL;
}

void viewAvailableRooms() {
    pthread_mutex_lock(&lock);
    printf("Available Rooms: ");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 0) {
            printf("%d ", rooms[i].roomNumber);
        }
    }
    printf("\n");
    pthread_mutex_unlock(&lock);
}

int main() {
    pthread_t thread1, thread2, thread3, thread4;
    pthread_mutex_init(&lock, NULL);

    initRooms();
    viewAvailableRooms();

    char guest1[] = "Alice";
    char guest2[] = "Bob";
    char guest3[] = "Charlie";
    
    // Simulating room bookings
    pthread_create(&thread1, NULL, bookRoom, guest1);
    pthread_create(&thread2, NULL, bookRoom, guest2);
    
    sleep(1);  // Delay to allow previous bookings to complete

    viewAvailableRooms();

    // More bookings
    pthread_create(&thread3, NULL, bookRoom, guest3);
    
    // Checking out
    pthread_create(&thread4, NULL, checkOut, guest1);
    
    // Joining all threads
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);
    pthread_join(thread4, NULL);

    viewAvailableRooms();

    pthread_mutex_destroy(&lock);

    return 0;
}