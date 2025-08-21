//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct Room {
    int room_no;
    char status;
    struct Customer *customer;
} Room;

typedef struct Customer {
    char name[50];
    int phone_no;
    char address[100];
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = 'O';
        rooms[i].customer = NULL;
    }
}

void check_in(char *name, int phone_no, char *address) {
    int available = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'O' && rooms[i].customer == NULL) {
            available = 1;
            rooms[i].customer = malloc(sizeof(Customer));
            strcpy(customers[i].name, name);
            customers[i].phone_no = phone_no;
            strcpy(customers[i].address, address);
            rooms[i].status = 'B';
            printf("Room No. %d booked for %s.\n", rooms[i].room_no, customers[i].name);
            return;
        }
    }

    if (!available) {
        printf("No rooms available.\n");
    }
}

void check_out(int room_no) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no == room_no) {
            rooms[i].status = 'O';
            rooms[i].customer = NULL;
            printf("Room No. %d vacated.\n", room_no);
            return;
        }
    }

    printf("Room No. %d not found.\n", room_no);
}

int main() {
    initialize_rooms();

    check_in("John Doe", 123456, "123 Main St.");
    check_in("Jane Doe", 456789, "456 Oak Ave.");
    check_out(1);
    check_out(2);

    return 0;
}