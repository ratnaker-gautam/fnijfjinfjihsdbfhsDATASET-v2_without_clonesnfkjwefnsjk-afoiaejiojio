//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000

typedef struct {
    int room_number;
    char guest_name[50];
    int days_stayed;
    double total_cost;
} Guest;

Guest guests[MAX_GUESTS];

int num_guests = 0;

void add_guest(int room_number, char* guest_name, int days_stayed, double total_cost) {
    guests[num_guests].room_number = room_number;
    strcpy(guests[num_guests].guest_name, guest_name);
    guests[num_guests].days_stayed = days_stayed;
    guests[num_guests].total_cost = total_cost;
    num_guests++;
}

void print_guests() {
    printf("Guest Information:\n");
    printf("-----------------\n");
    for (int i = 0; i < num_guests; i++) {
        printf("Room Number: %d\n", guests[i].room_number);
        printf("Guest Name: %s\n", guests[i].guest_name);
        printf("Days Stayed: %d\n", guests[i].days_stayed);
        printf("Total Cost: $%.2f\n\n", guests[i].total_cost);
    }
}

int main() {
    int choice;
    while (1) {
        printf("Hotel Management System\n");
        printf("-------------------------\n");
        printf("1. Add Guest\n");
        printf("2. Print Guest Information\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int room_number;
                char guest_name[50];
                int days_stayed;
                double total_cost;

                printf("Enter Room Number: ");
                scanf("%d", &room_number);

                printf("Enter Guest Name: ");
                scanf("%s", guest_name);

                printf("Enter Days Stayed: ");
                scanf("%d", &days_stayed);

                printf("Enter Total Cost: $");
                scanf("%lf", &total_cost);

                add_guest(room_number, guest_name, days_stayed, total_cost);
                break;

            case 2:
                print_guests();
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}