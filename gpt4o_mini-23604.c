//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 50

typedef struct {
    int roomNumber;
    char type[20]; // e.g., Single, Double, Suite
    float price;
    int available;
} Room;

typedef struct {
    char name[50];
    int age;
    char phone[15];
    int roomNumber;
} Guest;

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
int roomCount = 0;
int guestCount = 0;

void initRooms() {
    // Initializing rooms with some dummy values
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i < 20) {
            strcpy(rooms[i].type, "Single");
            rooms[i].price = 50.0;
            rooms[i].available = 1;
        } else if (i < 40) {
            strcpy(rooms[i].type, "Double");
            rooms[i].price = 80.0;
            rooms[i].available = 1;
        } else {
            strcpy(rooms[i].type, "Suite");
            rooms[i].price = 150.0;
            rooms[i].available = 1;
        }
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].available) {
            printf("Room Number: %d, Type: %s, Price: %.2f\n", 
                rooms[i].roomNumber, rooms[i].type, rooms[i].price);
        }
    }
}

void addGuest() {
    if (guestCount >= MAX_GUESTS) {
        printf("Guest list is full!\n");
        return;
    }

    Guest newGuest;
    printf("Enter guest name: ");
    scanf(" %[^\n]%*c", newGuest.name);
    printf("Enter guest age: ");
    scanf("%d", &newGuest.age);
    printf("Enter guest phone: ");
    scanf(" %[^\n]%*c", newGuest.phone);

    printf("Select room number: ");
    int roomNumber;
    scanf("%d", &roomNumber);

    // Find the room and mark it as occupied
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber && rooms[i].available) {
            rooms[i].available = 0;
            newGuest.roomNumber = roomNumber;
            guests[guestCount++] = newGuest;
            printf("Guest '%s' added to room %d.\n", newGuest.name, roomNumber);
            return;
        }
    }

    printf("Room not available!\n");
}

void displayGuests() {
    printf("\nCurrent Guests:\n");
    for (int i = 0; i < guestCount; i++) {
        printf("Name: %s, Age: %d, Phone: %s, Room Number: %d\n", 
            guests[i].name, guests[i].age, guests[i].phone, guests[i].roomNumber);
    }
}

void checkoutGuest() {
    printf("Enter room number to checkout: ");
    int roomNumber;
    scanf("%d", &roomNumber);

    for (int i = 0; i < guestCount; i++) {
        if (guests[i].roomNumber == roomNumber) {
            // Mark room as available
            for (int j = 0; j < roomCount; j++) {
                if (rooms[j].roomNumber == roomNumber) {
                    rooms[j].available = 1;
                    break;
                }
            }
            printf("Guest '%s' has checked out from room %d.\n", guests[i].name, roomNumber);
            // Remove guest from list
            for (int j = i; j < guestCount - 1; j++) {
                guests[j] = guests[j + 1];
            }
            guestCount--;
            return;
        }
    }

    printf("No guest found in this room.\n");
}

void menu() {
    int choice;
    while (1) {
        printf("\n1. Display Rooms\n");
        printf("2. Add Guest\n");
        printf("3. Display Guests\n");
        printf("4. Checkout Guest\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                addGuest();
                break;
            case 3:
                displayGuests();
                break;
            case 4:
                checkoutGuest();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

int main() {
    initRooms();
    menu();
    return 0;
}