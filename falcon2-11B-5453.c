//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: surprised
#include <stdio.h>

int main() {
    int num_rooms = 10; //Number of rooms in the hotel

    int guests_in_room[10]; //Array to keep track of guests in each room

    for (int i = 0; i < num_rooms; i++) {
        guests_in_room[i] = 0; //Initialize each room with 0 guests
    }

    int check_in_count = 0; //Keep track of number of guests checking in

    while (check_in_count < num_rooms) {
        int room_number;
        printf("Enter room number: ");
        scanf("%d", &room_number); //Get room number from user

        if (room_number >= 0 && room_number < num_rooms) {
            guests_in_room[room_number]++; //Increment number of guests in room
            check_in_count++; //Increment check-in count
        } else {
            printf("Invalid room number.\n");
        }
    }

    printf("Number of guests checking in: %d\n", check_in_count);

    int guests_out_count = 0; //Keep track of number of guests checking out

    while (guests_out_count < num_rooms) {
        int room_number;
        printf("Enter room number: ");
        scanf("%d", &room_number); //Get room number from user

        if (room_number >= 0 && room_number < num_rooms) {
            guests_in_room[room_number]--; //Decrement number of guests in room
            guests_out_count++; //Increment check-out count
        } else {
            printf("Invalid room number.\n");
        }
    }

    printf("Number of guests checking out: %d\n", guests_out_count);

    int total_guests = 0; //Calculate total number of guests

    for (int i = 0; i < num_rooms; i++) {
        total_guests += guests_in_room[i]; //Add number of guests in each room
    }

    printf("Total number of guests: %d\n", total_guests);

    return 0;
}