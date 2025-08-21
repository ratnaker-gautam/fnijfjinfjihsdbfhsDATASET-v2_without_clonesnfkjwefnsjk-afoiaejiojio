//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10

typedef struct {
    char name[50];
    char room_number[10];
    int check_in_time;
    int check_out_time;
    float total_amount;
} guest_t;

typedef struct {
    char name[20];
    int num_guests;
    float total_revenue;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

void check_in(int room_number, char *name) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].room_number[0] = room_number;
            guests[i].check_in_time = clock();
            break;
        }
    }
}

void check_out(int room_number, char *name) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].check_out_time = clock();
            guests[i].total_amount += (guests[i].check_out_time - guests[i].check_in_time);
            break;
        }
    }
}

void display_guests() {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        printf("%d - %s (%s) - %d\n", i, guests[i].name, guests[i].room_number, guests[i].total_amount);
    }
}

void display_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("%d - %s - %d\n", i, rooms[i].name, rooms[i].total_revenue);
    }
}

int main() {
    int i, j;
    char name[50];
    char room_number[10];

    // Initialize guest and room arrays
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number[0] = '\0';
        guests[i].check_in_time = 0;
        guests[i].check_out_time = 0;
        guests[i].total_amount = 0.0;
    }

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].num_guests = 0;
        rooms[i].total_revenue = 0.0;
    }

    // Simulate guest arrivals and departures
    for (i = 0; i < 10; i++) {
        printf("Guest %d arriving...\n", i + 1);
        scanf("%s", name);
        check_in(i % 2 == 0 ? 1 : 2, name);
    }

    for (i = 0; i < 10; i++) {
        printf("Guest %d departing...\n", i + 1);
        scanf("%s", name);
        check_out(i % 2 == 0 ? 1 : 2, name);
    }

    // Display guests and rooms
    display_guests();
    display_rooms();

    return 0;
}