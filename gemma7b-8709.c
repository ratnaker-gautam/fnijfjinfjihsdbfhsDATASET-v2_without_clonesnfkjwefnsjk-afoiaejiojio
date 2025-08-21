//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct Guest {
    char name[50];
    int room_no;
    int num_days;
    float total_cost;
} Guest;

typedef struct Room {
    int room_no;
    int capacity;
    float rate;
} Room;

Guest guests[MAX_GUESTS];
Room rooms[MAX_ROOMS];

void calculate_guest_cost(Guest *g) {
    int days = g->num_days;
    float rate = rooms[g->room_no].rate;
    g->total_cost = days * rate;
}

void check_in(Guest *g) {
    printf("Welcome, %s! Please take your seat in room %d.\n", g->name, g->room_no);
}

void check_out(Guest *g) {
    printf("Thank you for your stay, %s. We hope you enjoyed your time.\n", g->name);
}

int main() {
    int i, j;
    Guest *g;
    Room *r;

    // Initialize guests and rooms
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_no = 0;
        guests[i].num_days = 0;
        guests[i].total_cost = 0.0f;
    }

    for (j = 0; j < MAX_ROOMS; j++) {
        rooms[j].room_no = 0;
        rooms[j].capacity = 0;
        rooms[j].rate = 0.0f;
    }

    // Create a guest
    g = &guests[0];
    strcpy(g->name, "John Doe");
    g->room_no = 1;
    g->num_days = 3;

    // Calculate guest cost
    calculate_guest_cost(g);

    // Check in the guest
    check_in(g);

    // Check out the guest
    check_out(g);

    return 0;
}