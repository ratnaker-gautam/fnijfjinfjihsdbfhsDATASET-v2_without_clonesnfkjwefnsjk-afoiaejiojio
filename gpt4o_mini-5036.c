//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000

struct Room {
    int roomNumber;
    char type[20]; // e.g., "Single", "Double", "Suite"
    int isOccupied;
};

struct Guest {
    int guestID;
    char name[50];
    int age;
    char phone[15];
    int roomNumber;
};

struct Hotel {
    struct Room rooms[MAX_ROOMS];
    struct Guest guests[MAX_GUESTS];
    int roomCount;
    int guestCount;
};

// Function prototypes
void initializeHotel(struct Hotel *hotel);
void displayAvailableRooms(struct Hotel *hotel);
int checkInGuest(struct Hotel *hotel, char *name, int age, char *phone);
void checkOutGuest(struct Hotel *hotel, int guestID);
void displayGuestList(struct Hotel *hotel);
void roomStatistics(struct Hotel *hotel);
void clearInputBuffer();

int main() {
    struct Hotel hotel;
    initializeHotel(&hotel);
    int choice;

    do {
        printf("\nWelcome to the Hotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check-in Guest\n");
        printf("3. Check-out Guest\n");
        printf("4. Display Guest List\n");
        printf("5. Room Statistics\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                displayAvailableRooms(&hotel);
                break;
            case 2: {
                char name[50];
                int age;
                char phone[15];

                printf("Enter Guest Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0; // remove newline
                printf("Enter Guest Age: ");
                scanf("%d", &age);
                clearInputBuffer();
                printf("Enter Guest Phone: ");
                fgets(phone, sizeof(phone), stdin);
                phone[strcspn(phone, "\n")] = 0; // remove newline

                int guestID = checkInGuest(&hotel, name, age, phone);
                if (guestID != -1) {
                    printf("Guest checked in successfully with ID: %d\n", guestID);
                }
                break;
            }
            case 3: {
                int guestID;
                printf("Enter Guest ID to check out: ");
                scanf("%d", &guestID);
                checkOutGuest(&hotel, guestID);
                break;
            }
            case 4:
                displayGuestList(&hotel);
                break;
            case 5:
                roomStatistics(&hotel);
                break;
            case 6:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void initializeHotel(struct Hotel *hotel) {
    hotel->roomCount = 0;
    hotel->guestCount = 0;

    // Initialize rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        strcpy(hotel->rooms[i].type, (i % 3 == 0) ? "Single" : (i % 3 == 1) ? "Double" : "Suite");
        hotel->rooms[i].isOccupied = 0; // not occupied
        hotel->roomCount++;
    }
}

void displayAvailableRooms(struct Hotel *hotel) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < hotel->roomCount; i++) {
        if (!hotel->rooms[i].isOccupied) {
            printf("Room Number: %d, Type: %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].type);
        }
    }
}

int checkInGuest(struct Hotel *hotel, char *name, int age, char *phone) {
    if (hotel->guestCount >= MAX_GUESTS) {
        printf("Hotel is full! Cannot check in more guests.\n");
        return -1;
    }

    for (int i = 0; i < hotel->roomCount; i++) {
        if (!hotel->rooms[i].isOccupied) {
            hotel->guests[hotel->guestCount].guestID = hotel->guestCount + 1;
            strcpy(hotel->guests[hotel->guestCount].name, name);
            hotel->guests[hotel->guestCount].age = age;
            strcpy(hotel->guests[hotel->guestCount].phone, phone);
            hotel->guests[hotel->guestCount].roomNumber = hotel->rooms[i].roomNumber;

            hotel->rooms[i].isOccupied = 1; // mark as occupied
            hotel->guestCount++;

            return hotel->guests[hotel->guestCount - 1].guestID;
        }
    }
    return -1; // if no available room
}

void checkOutGuest(struct Hotel *hotel, int guestID) {
    if (guestID > hotel->guestCount || guestID < 1) {
        printf("Invalid Guest ID!\n");
        return;
    }

    int index = guestID - 1;
    int roomNumber = hotel->guests[index].roomNumber;
    hotel->rooms[roomNumber - 1].isOccupied = 0; // mark room as free
    printf("Guest %s checked out from room %d.\n", hotel->guests[index].name, roomNumber);

    // Shift all guests' entries
    for (int i = index; i < hotel->guestCount - 1; i++) {
        hotel->guests[i] = hotel->guests[i + 1];
    }
    hotel->guestCount--;
}

void displayGuestList(struct Hotel *hotel) {
    printf("\nCurrent Guests:\n");
    for (int i = 0; i < hotel->guestCount; i++) {
        printf("Guest ID: %d, Name: %s, Age: %d, Phone: %s, Room Number: %d\n",
               hotel->guests[i].guestID,
               hotel->guests[i].name,
               hotel->guests[i].age,
               hotel->guests[i].phone,
               hotel->guests[i].roomNumber);
    }
}

void roomStatistics(struct Hotel *hotel) {
    int totalRooms = hotel->roomCount;
    int occupiedRooms = 0;
    int singleRooms = 0;
    int doubleRooms = 0;
    int suiteRooms = 0;

    for (int i = 0; i < totalRooms; i++) {
        if (hotel->rooms[i].isOccupied) {
            occupiedRooms++;
        }
        if (strcmp(hotel->rooms[i].type, "Single") == 0) {
            singleRooms++;
        } else if (strcmp(hotel->rooms[i].type, "Double") == 0) {
            doubleRooms++;
        } else if (strcmp(hotel->rooms[i].type, "Suite") == 0) {
            suiteRooms++;
        }
    }

    printf("\nRoom Statistics:\n");
    printf("Total Rooms: %d\n", totalRooms);
    printf("Occupied Rooms: %d\n", occupiedRooms);
    printf("Available Rooms: %d\n", totalRooms - occupiedRooms);
    printf("Single Rooms: %d, Occupied: %d\n", singleRooms, singleRooms - occupiedRooms);
    printf("Double Rooms: %d, Occupied: %d\n", doubleRooms, doubleRooms - occupiedRooms);
    printf("Suite Rooms: %d, Occupied: %d\n", suiteRooms, suiteRooms - occupiedRooms);
}

void clearInputBuffer() {
    while (getchar() != '\n');
}