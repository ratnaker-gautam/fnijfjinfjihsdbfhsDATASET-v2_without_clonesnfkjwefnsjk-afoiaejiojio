//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ROOMS 10

typedef struct {
    int number;
    char status;
    float price;
} Room;

typedef struct Node {
    int roomNumber;
    struct Node *next;
} Node;

Node *availableRooms = NULL;
Room rooms[NUM_ROOMS];

void initializeRooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'A';
        rooms[i].price = 50.0;
    }
}

void addAvailableRoom(int roomNumber) {
    Node *newNode = malloc(sizeof(Node));
    newNode->roomNumber = roomNumber;
    newNode->next = availableRooms;
    availableRooms = newNode;
}

void removeAvailableRoom(int roomNumber) {
    Node *current = availableRooms;
    Node *previous = NULL;

    while (current != NULL && current->roomNumber != roomNumber) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Room %d not found.\n", roomNumber);
        return;
    }

    if (previous == NULL) {
        availableRooms = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
}

void printAvailableRooms() {
    Node *current = availableRooms;

    printf("Available Rooms:\n");
    while (current != NULL) {
        printf("Room %d\n", current->roomNumber);
        current = current->next;
    }
}

void bookRoom(int roomNumber) {
    Room *room = &rooms[roomNumber - 1];

    if (room->status == 'B') {
        printf("Room %d is already booked.\n", roomNumber);
        return;
    }

    room->status = 'B';

    addAvailableRoom(roomNumber);
}

int main() {
    initializeRooms();

    int choice, roomNumber;

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Add available room\n");
        printf("2. Book room\n");
        printf("3. View available rooms\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number to add: ");
                scanf("%d", &roomNumber);
                if (rooms[roomNumber - 1].status == 'A') {
                    bookRoom(roomNumber);
                    printf("Room %d booked successfully.\n", roomNumber);
                } else {
                    printf("Room %d is already booked.\n", roomNumber);
                }
                break;
            case 2:
                printf("Enter room number to book: ");
                scanf("%d", &roomNumber);
                if (rooms[roomNumber - 1].status == 'A') {
                    bookRoom(roomNumber);
                } else {
                    printf("Room %d is already booked.\n", roomNumber);
                }
                break;
            case 3:
                printAvailableRooms();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}