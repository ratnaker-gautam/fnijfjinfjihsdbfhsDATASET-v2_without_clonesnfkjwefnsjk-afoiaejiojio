//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Initialize random number generator

    int num_rooms = 10; // Number of rooms in the hotel
    int num_guests = 0; // Number of guests currently staying at the hotel
    int room_num[num_rooms]; // Array to store room numbers
    char guest_name[50][50]; // Array to store guest names
    char room_numbers[50][50]; // Array to store room numbers

    for (int i = 0; i < num_rooms; i++) {
        room_num[i] = rand() % 100; // Generate random room number between 0 and 99
        sprintf(room_numbers, "Room %d", room_num[i]); // Convert room number to string
    }

    printf("Welcome to the Peaceful Hotel Management System!\n");
    printf("Current Room Numbers:\n");
    for (int i = 0; i < num_rooms; i++) {
        printf("%s\n", room_numbers);
    }

    while (num_guests < num_rooms) {
        printf("New guest arrived!\n");
        printf("Enter guest name: ");
        scanf("%s", guest_name);
        printf("Enter room number: ");
        scanf("%s", room_numbers);

        int index = 0;
        for (int i = 0; i < num_rooms; i++) {
            if (strcmp(room_numbers, room_numbers[i]) == 0) {
                index = i;
                break;
            }
        }

        if (index == 0) {
            printf("No available rooms!\n");
        } else {
            room_num[index] = rand() % 100; // Assign a new random room number to the guest
            sprintf(guest_name[num_guests], "%s", guest_name); // Update guest name array
            printf("Guest %s has been assigned to Room %d\n", guest_name[num_guests], room_num[index]);
            num_guests++; // Increase the number of guests staying at the hotel
        }
    }

    printf("Current Room Occupancy:\n");
    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(room_numbers, room_numbers[i]) == 0) {
            printf("Room %d is occupied by %s\n", room_num[i], guest_name[i]);
        } else {
            printf("Room %d is unoccupied\n", room_num[i]);
        }
    }

    return 0;
}