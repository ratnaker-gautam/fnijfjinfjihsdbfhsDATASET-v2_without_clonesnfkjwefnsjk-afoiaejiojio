//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 10

typedef struct Room {
    int room_no;
    char status;
    float rate;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = 'O';
        rooms[i].rate = 0.0f;
    }
}

void display_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room No: %d, Status: %c, Rate: %.2f\n", rooms[i].room_no, rooms[i].status, rooms[i].rate);
    }
}

void book_room(int room_no) {
    if (rooms[room_no - 1].status == 'O') {
        rooms[room_no - 1].status = 'B';
        printf("Room booked successfully.\n");
    } else {
        printf("Room not available.\n");
    }
}

void calculate_bill(int room_no, int days) {
    float total_bill = rooms[room_no - 1].rate * days;
    printf("Total bill: %.2f\n", total_bill);
}

int main() {
    initialize_rooms();
    display_rooms();

    book_room(2);
    book_room(5);

    display_rooms();

    calculate_bill(2, 3);
    calculate_bill(5, 2);

    return 0;
}