//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

struct room {
    int room_id;
    char room_type[50];
    int number_of_beds;
    float rate;
};

int main() {
    struct room room1, room2, room3;

    // Creating the rooms
    room1.room_id = 101;
    room1.room_type[0] = 'S';
    room1.number_of_beds = 2;
    room1.rate = 150.0;

    room2.room_id = 102;
    room2.room_type[0] = 'L';
    room2.number_of_beds = 3;
    room2.rate = 200.0;

    room3.room_id = 103;
    room3.room_type[0] = 'P';
    room3.number_of_beds = 4;
    room3.rate = 250.0;

    // Displaying the rooms
    printf("Room 101 (Standard Double)\n");
    printf("Room ID: %d\n", room1.room_id);
    printf("Room Type: %s\n", room1.room_type);
    printf("Number of Beds: %d\n", room1.number_of_beds);
    printf("Rate: $%.2f\n\n", room1.rate);

    printf("Room 102 (Luxury Triple)\n");
    printf("Room ID: %d\n", room2.room_id);
    printf("Room Type: %s\n", room2.room_type);
    printf("Number of Beds: %d\n", room2.number_of_beds);
    printf("Rate: $%.2f\n\n", room2.rate);

    printf("Room 103 (Penthouse Suite)\n");
    printf("Room ID: %d\n", room3.room_id);
    printf("Room Type: %s\n", room3.room_type);
    printf("Number of Beds: %d\n", room3.number_of_beds);
    printf("Rate: $%.2f\n\n", room3.rate);

    return 0;
}