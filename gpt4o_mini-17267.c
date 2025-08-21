//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define TOTAL_ROOMS 10

typedef struct {
    int roomNumber;
    int isVacant;
    char guestName[50];
} Room;

Room hotel[TOTAL_ROOMS];

// Function prototypes
void initializeRooms();
void* bookRoom(void* arg);
void* checkOutRoom(void* arg);
void checkAvailability();

int main() {
    pthread_t threads[20];
    char command[50];
    int index = 0;

    initializeRooms();

    printf("Welcome to the Hotel Management System!\n");
    
    while (1) {
        printf("Enter 'book <name>' to book a room, 'checkout <name>' to check out, or 'exit' to quit:\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strncmp(command, "book", 4) == 0) {
            char* guestName = command + 5;
            pthread_create(&threads[index++], NULL, bookRoom, (void*)guestName);
        } else if (strncmp(command, "checkout", 8) == 0) {
            char* guestName = command + 9;
            pthread_create(&threads[index++], NULL, checkOutRoom, (void*)guestName);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }

        // To wait for threads to finish before starting new commands
        for (int i = 0; i < index; i++) {
            pthread_join(threads[i], NULL);
        }
        index = 0;

        checkAvailability();
    }

    printf("Thank you for using the Hotel Management System!\n");
    return 0;
}

void initializeRooms() {
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isVacant = 1; // All rooms are initially vacant
        strcpy(hotel[i].guestName, "");
    }
}

void* bookRoom(void* arg) {
    char* guestName = (char*)arg;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (hotel[i].isVacant) {
            hotel[i].isVacant = 0;
            strcpy(hotel[i].guestName, guestName);
            printf("Room %d booked for %s.\n", hotel[i].roomNumber, guestName);
            return NULL;
        }
    }
    printf("No rooms available for %s.\n", guestName);
    return NULL;
}

void* checkOutRoom(void* arg) {
    char* guestName = (char*)arg;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (!hotel[i].isVacant && strcmp(hotel[i].guestName, guestName) == 0) {
            hotel[i].isVacant = 1;
            strcpy(hotel[i].guestName, "");
            printf("%s checked out from Room %d.\n", guestName, hotel[i].roomNumber);
            return NULL;
        }
    }
    printf("%s was not found in any room.\n", guestName);
    return NULL;
}

void checkAvailability() {
    printf("Current room availability:\n");
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (hotel[i].isVacant) {
            printf("Room %d is available.\n", hotel[i].roomNumber);
        } else {
            printf("Room %d is occupied by %s.\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}