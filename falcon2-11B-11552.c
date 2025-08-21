//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Room {
    int id;
    char name[20];
    int beds;
    int guests;
    double price;
};

struct Hotel {
    int id;
    char name[20];
    int rooms;
    int guests;
    double revenue;
};

struct Hotel hotel = {0, "ABC Hotel", 0, 0, 0.0};
struct Room room1 = {1, "Room 1", 2, 0, 50.0};
struct Room room2 = {2, "Room 2", 2, 0, 60.0};
struct Room room3 = {3, "Room 3", 1, 0, 40.0};

int main() {
    // Add hotel
    hotel.id = 1;
    strcpy(hotel.name, "ABC Hotel");
    hotel.rooms = 3;
    hotel.guests = 0;
    hotel.revenue = 0.0;
    
    // Add rooms
    room1.id = 1;
    strcpy(room1.name, "Room 1");
    room1.beds = 2;
    room1.guests = 0;
    room1.price = 50.0;
    
    room2.id = 2;
    strcpy(room2.name, "Room 2");
    room2.beds = 2;
    room2.guests = 0;
    room2.price = 60.0;
    
    room3.id = 3;
    strcpy(room3.name, "Room 3");
    room3.beds = 1;
    room3.guests = 0;
    room3.price = 40.0;
    
    // Add guests
    hotel.guests = 2;
    
    // Calculate revenue
    hotel.revenue = hotel.rooms * room1.price + hotel.rooms * room2.price + hotel.rooms * room3.price;
    
    // Print hotel details
    printf("Hotel ID: %d\n", hotel.id);
    printf("Hotel Name: %s\n", hotel.name);
    printf("Number of Rooms: %d\n", hotel.rooms);
    printf("Number of Guests: %d\n", hotel.guests);
    printf("Total Revenue: $%.2f\n", hotel.revenue);
    
    // Print room details
    printf("Room 1: %s\n", room1.name);
    printf("Beds: %d\n", room1.beds);
    printf("Price: $%.2f\n", room1.price);
    printf("Room 2: %s\n", room2.name);
    printf("Beds: %d\n", room2.beds);
    printf("Price: $%.2f\n", room2.price);
    printf("Room 3: %s\n", room3.name);
    printf("Beds: %d\n", room3.beds);
    printf("Price: $%.2f\n", room3.price);
    
    return 0;
}