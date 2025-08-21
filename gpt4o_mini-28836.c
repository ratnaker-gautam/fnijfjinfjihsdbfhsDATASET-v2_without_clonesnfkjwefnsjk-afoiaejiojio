//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_AMENITIES 10
#define MAX_NAME_LENGTH 50

typedef enum { SINGLE, DOUBLE, SUITE } RoomType;

typedef struct {
    int roomNumber;
    RoomType type;
    int price;
    int isBooked;
    char guestName[MAX_NAME_LENGTH];
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int cost;
} Amenity;

typedef struct {
    Room rooms[MAX_ROOMS];
    Amenity amenities[MAX_AMENITIES];
    int totalRooms;
    int totalAmenities;
} Hotel;

void initializeHotel(Hotel *hotel) {
    hotel->totalRooms = 0;
    hotel->totalAmenities = 0;
}

void addRoom(Hotel *hotel, int roomNumber, RoomType type, int price) {
    if (hotel->totalRooms < MAX_ROOMS) {
        Room newRoom = {roomNumber, type, price, 0, ""};
        hotel->rooms[hotel->totalRooms++] = newRoom;
        printf("Room %d added successfully.\n", roomNumber);
    } else {
        printf("Room capacity reached. Unable to add room.\n");
    }
}

void addAmenity(Hotel *hotel, char *name, int cost) {
    if (hotel->totalAmenities < MAX_AMENITIES) {
        Amenity newAmenity;
        strncpy(newAmenity.name, name, MAX_NAME_LENGTH);
        newAmenity.cost = cost;
        hotel->amenities[hotel->totalAmenities++] = newAmenity;
        printf("Amenity %s added successfully.\n", name);
    } else {
        printf("Amenity capacity reached. Unable to add amenity.\n");
    }
}

void bookRoom(Hotel *hotel, int roomNumber, const char *guestName) {
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].roomNumber == roomNumber && !hotel->rooms[i].isBooked) {
            hotel->rooms[i].isBooked = 1;
            strncpy(hotel->rooms[i].guestName, guestName, MAX_NAME_LENGTH);
            printf("Room %d booked successfully for %s.\n", roomNumber, guestName);
            return;
        }
    }
    printf("Room %d is either not available or already booked.\n", roomNumber);
}

void displayRooms(Hotel *hotel) {
    printf("Available Rooms:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (!hotel->rooms[i].isBooked) {
            printf("Room Number: %d, Type: %d, Price: %d\n", 
                   hotel->rooms[i].roomNumber, 
                   hotel->rooms[i].type, 
                   hotel->rooms[i].price);
        }
    }
}

void displayAmenities(Hotel *hotel) {
    printf("Available Amenities:\n");
    for (int i = 0; i < hotel->totalAmenities; i++) {
        printf("Amenity: %s, Cost: %d\n", 
               hotel->amenities[i].name, 
               hotel->amenities[i].cost);
    }
}

void checkOutRoom(Hotel *hotel, int roomNumber) {
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].roomNumber == roomNumber && hotel->rooms[i].isBooked) {
            hotel->rooms[i].isBooked = 0;
            printf("Room %d checked out successfully.\n", roomNumber);
            return;
        }
    }
    printf("Room %d is not booked or does not exist.\n", roomNumber);
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel);

    addRoom(&hotel, 101, SINGLE, 100);
    addRoom(&hotel, 102, DOUBLE, 150);
    addRoom(&hotel, 201, SUITE, 250);
    
    addAmenity(&hotel, "WiFi", 10);
    addAmenity(&hotel, "Breakfast", 20);
    
    displayRooms(&hotel);
    displayAmenities(&hotel);

    bookRoom(&hotel, 101, "John Doe");
    bookRoom(&hotel, 202, "Jane Doe"); // Invalid room number test
    displayRooms(&hotel);

    checkOutRoom(&hotel, 101);
    checkOutRoom(&hotel, 202); // Invalid check-out test
    displayRooms(&hotel);

    return 0;
}