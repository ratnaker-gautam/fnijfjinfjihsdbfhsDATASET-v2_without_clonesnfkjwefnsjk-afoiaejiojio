//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 5

typedef struct {
    int roomNumber;
    char guestName[50];
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];
pthread_mutex_t lock;

void initializeRooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // 0 means unoccupied
    }
}

void* checkIn(void *arg) {
    char *guestName = (char *)arg;
    int assignedRoom = -1;

    pthread_mutex_lock(&lock);
    for(int i = 0; i < MAX_ROOMS; i++) {
        if(hotelRooms[i].isOccupied == 0) {
            hotelRooms[i].isOccupied = 1;
            strncpy(hotelRooms[i].guestName, guestName, sizeof(hotelRooms[i].guestName) - 1);
            hotelRooms[i].guestName[sizeof(hotelRooms[i].guestName) - 1] = '\0'; // Ensure null termination
            assignedRoom = hotelRooms[i].roomNumber;
            printf("Check-in successful: %s assigned to Room %d\n", guestName, assignedRoom);
            break;
        }
    }
    pthread_mutex_unlock(&lock);

    if(assignedRoom == -1) {
        printf("No available rooms for %s\n", guestName);
    }

    return NULL;
}

void* checkOut(void *arg) {
    int roomNumber = *((int *)arg);
    free(arg);

    pthread_mutex_lock(&lock);
    if(hotelRooms[roomNumber - 1].isOccupied == 1) {
        printf("Check-out successful: %s from Room %d\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
        hotelRooms[roomNumber - 1].isOccupied = 0; // Set as unoccupied
        hotelRooms[roomNumber - 1].guestName[0] = '\0'; // Clear guest name
    } else {
        printf("Room %d is already unoccupied.\n", roomNumber);
    }
    pthread_mutex_unlock(&lock);

    return NULL;
}

void* roomService(void *arg) {
    int roomNumber = *((int *)arg);
    free(arg);
    
    pthread_mutex_lock(&lock);
    if(hotelRooms[roomNumber - 1].isOccupied == 1) {
        printf("Room Service: %s - Services are being provided to Room %d.\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
    } else {
        printf("Room Service: Room %d is unoccupied.\n", roomNumber);
    }
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t guests[MAX_GUESTS];
    pthread_t roomServiceThreads[MAX_GUESTS];
    int choice;

    pthread_mutex_init(&lock, NULL);
    initializeRooms();

    while(1) {
        printf("\nHotel Management System\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. Room Service\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if(choice == 1) {
            char name[50];
            printf("Enter guest name for check-in: ");
            scanf("%s", name);
            pthread_create(&guests[0], NULL, checkIn, (void *)strdup(name));
            pthread_join(guests[0], NULL);
        } else if(choice == 2) {
            int *roomNum = malloc(sizeof(int));
            printf("Enter room number for check-out: ");
            scanf("%d", roomNum);
            pthread_create(&guests[0], NULL, checkOut, (void *)roomNum);
            pthread_join(guests[0], NULL);
        } else if(choice == 3) {
            int *roomNum = malloc(sizeof(int));
            printf("Enter room number for room service: ");
            scanf("%d", roomNum);
            pthread_create(&roomServiceThreads[0], NULL, roomService, (void *)roomNum);
            pthread_join(roomServiceThreads[0], NULL);
        } else if(choice == 4) {
            printf("Exiting Hotel Management System. Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }

    pthread_mutex_destroy(&lock);
    return 0;
}