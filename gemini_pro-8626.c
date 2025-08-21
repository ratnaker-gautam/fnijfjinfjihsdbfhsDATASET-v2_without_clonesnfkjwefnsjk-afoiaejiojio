//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct room {
    int number;
    int capacity;
    int price;
    int available;
} room;

typedef struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int num_nights;
    int room_number;
} guest;

room rooms[] = {
    {101, 2, 100, 1},
    {102, 4, 150, 1},
    {103, 6, 200, 1},
    {104, 8, 250, 1},
    {105, 10, 300, 1}
};

guest guests[] = {
    {"John Doe", "123 Main Street", "555-1212", "john.doe@email.com", 2, 101},
    {"Jane Doe", "456 Elm Street", "555-1213", "jane.doe@email.com", 3, 102},
    {"Bob Smith", "789 Oak Street", "555-1214", "bob.smith@email.com", 4, 103},
    {"Alice Smith", "1011 Pine Street", "555-1215", "alice.smith@email.com", 5, 104},
    {"Tom Jones", "1213 Maple Street", "555-1216", "tom.jones@email.com", 6, 105}
};

int num_rooms = sizeof(rooms) / sizeof(room);
int num_guests = sizeof(guests) / sizeof(guest);

void print_rooms() {
    printf("Rooms:\n");
    for (int i = 0; i < num_rooms; i++) {
        printf("Room %d: capacity %d, price %d, available %d\n", rooms[i].number, rooms[i].capacity, rooms[i].price, rooms[i].available);
    }
}

void print_guests() {
    printf("Guests:\n");
    for (int i = 0; i < num_guests; i++) {
        printf("Guest %d: %s, %s, %s, %s, %d, %d\n", i + 1, guests[i].name, guests[i].address, guests[i].phone, guests[i].email, guests[i].num_nights, guests[i].room_number);
    }
}

int main() {
    print_rooms();
    print_guests();
    return 0;
}