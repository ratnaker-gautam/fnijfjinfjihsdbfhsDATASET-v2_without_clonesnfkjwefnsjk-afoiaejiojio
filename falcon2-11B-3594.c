//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Define data structure for room details
struct Room {
    char room_number[10];
    int price;
    char bed_type[20];
    int available;
};

int main() {
    // Create an array of room details
    struct Room rooms[100];

    // Fill in the room details
    rooms[0].room_number[0] = '1';
    rooms[0].room_number[1] = '2';
    rooms[0].room_number[2] = '3';
    rooms[0].room_number[3] = '4';
    rooms[0].room_number[4] = '5';
    rooms[0].room_number[5] = '\0';
    rooms[0].price = 120;
    rooms[0].bed_type[0] = 'S';
    rooms[0].bed_type[1] = 'M';
    rooms[0].bed_type[2] = 'L';
    rooms[0].bed_type[3] = 'XL';
    rooms[0].bed_type[4] = '\0';
    rooms[0].available = 1;

    rooms[1].room_number[0] = '1';
    rooms[1].room_number[1] = '2';
    rooms[1].room_number[2] = '3';
    rooms[1].room_number[3] = '4';
    rooms[1].room_number[4] = '5';
    rooms[1].room_number[5] = '\0';
    rooms[1].price = 130;
    rooms[1].bed_type[0] = 'S';
    rooms[1].bed_type[1] = 'M';
    rooms[1].bed_type[2] = 'L';
    rooms[1].bed_type[3] = 'XL';
    rooms[1].bed_type[4] = '\0';
    rooms[1].available = 1;

    rooms[2].room_number[0] = '1';
    rooms[2].room_number[1] = '2';
    rooms[2].room_number[2] = '3';
    rooms[2].room_number[3] = '4';
    rooms[2].room_number[4] = '5';
    rooms[2].room_number[5] = '\0';
    rooms[2].price = 140;
    rooms[2].bed_type[0] = 'S';
    rooms[2].bed_type[1] = 'M';
    rooms[2].bed_type[2] = 'L';
    rooms[2].bed_type[3] = 'XL';
    rooms[2].bed_type[4] = '\0';
    rooms[2].available = 1;

    // Print room details
    for (int i = 0; i < 100; i++) {
        if (rooms[i].available == 1) {
            printf("Room %s: %s - %s - %d\n", rooms[i].room_number, rooms[i].bed_type, "Available", rooms[i].price);
        } else {
            printf("Room %s: %s - %s - %d\n", rooms[i].room_number, rooms[i].bed_type, "Unavailable", rooms[i].price);
        }
    }

    return 0;
}