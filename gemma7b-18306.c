//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 10

typedef struct guest_info {
    char name[50];
    int room_no;
    int num_days;
    float total_bill;
} guest_info;

guest_info guests[MAX_GUESTS];

void calculate_bill(int room_no, int num_days) {
    switch (room_no) {
        case 1:
            guests[0].total_bill += num_days * 1000;
            break;
        case 2:
            guests[0].total_bill += num_days * 1500;
            break;
        case 3:
            guests[0].total_bill += num_days * 2000;
            break;
        default:
            printf("Error: Invalid room number.\n");
    }
}

void check_in(char name, int room_no, int num_days) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_no = room_no;
            guests[i].num_days = num_days;
            calculate_bill(room_no, num_days);
            return;
        }
    }

    printf("Error: No available rooms.\n");
}

void check_out(char name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].name[0] = '\0';
            guests[i].room_no = 0;
            guests[i].num_days = 0;
            guests[i].total_bill = 0.0f;
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

int main() {
    check_in("John Doe", 1, 3);
    check_in("Jane Doe", 2, 2);
    check_out("John Doe");
    check_out("Jane Doe");

    for (int i = 0; i < MAX_GUESTS; i++) {
        printf("Name: %s, Room No: %d, Number of Days: %d, Total Bill: %.2f\n", guests[i].name, guests[i].room_no, guests[i].num_days, guests[i].total_bill);
    }

    return 0;
}