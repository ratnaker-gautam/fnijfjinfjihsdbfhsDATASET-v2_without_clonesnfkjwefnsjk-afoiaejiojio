//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room_no;
    int num_days;
    float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void create_guest(int guest_id) {
    guests[guest_id].name[0] = '\0';
    guests[guest_id].room_no = 0;
    guests[guest_id].num_days = 0;
    guests[guest_id].total_cost = 0.0f;
}

void update_guest_info(int guest_id, char *name, int room_no, int num_days) {
    strcpy(guests[guest_id].name, name);
    guests[guest_id].room_no = room_no;
    guests[guest_id].num_days = num_days;
}

float calculate_guest_cost(int guest_id) {
    int days = guests[guest_id].num_days;
    float rate = 1000.0f;
    guests[guest_id].total_cost = days * rate;
    return guests[guest_id].total_cost;
}

void print_guest_info(int guest_id) {
    printf("Name: %s\n", guests[guest_id].name);
    printf("Room No: %d\n", guests[guest_id].room_no);
    printf("Number of Days: %d\n", guests[guest_id].num_days);
    printf("Total Cost: %.2f\n", guests[guest_id].total_cost);
}

int main() {
    int guest_id = 0;
    create_guest(guest_id);
    update_guest_info(guest_id, "John Doe", 101, 5);
    calculate_guest_cost(guest_id);
    print_guest_info(guest_id);

    return 0;
}