//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct room {
    int number;
    char type;
    int available;
    float rate;
};

struct guest {
    int id;
    char name[20];
    int room_number;
    char status;
    float total_bill;
};

void display_room(struct room *r) {
    printf("Room Number: %d\n", r->number);
    printf("Type: %c\n", r->type);
    printf("Available: %d\n", r->available);
    printf("Rate: %.2f\n", r->rate);
}

void display_guest(struct guest *g) {
    printf("Guest ID: %d\n", g->id);
    printf("Name: %s\n", g->name);
    printf("Room Number: %d\n", g->room_number);
    printf("Status: %c\n", g->status);
    printf("Total Bill: %.2f\n", g->total_bill);
}

int main() {
    struct room rooms[MAX];
    struct guest guests[MAX];

    // Initialize rooms and guests

    int i = 0;
    for (i = 0; i < MAX; i++) {
        rooms[i].number = i + 1;
        rooms[i].type = 'A';
        rooms[i].available = 1;
        rooms[i].rate = 1000.0;

        guests[i].id = i + 1;
        guests[i].name[0] = 'A' + i;
        guests[i].room_number = rooms[i].number;
        guests[i].status = 'O';
        guests[i].total_bill = 0.0;
    }

    // Display rooms and guests

    display_room(&rooms[0]);
    display_guest(&guests[0]);

    return 0;
}