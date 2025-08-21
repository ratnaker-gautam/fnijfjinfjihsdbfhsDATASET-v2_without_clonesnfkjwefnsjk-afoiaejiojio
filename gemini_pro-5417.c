//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char check_in[20];
    char check_out[20];
    int room_number;
    int num_adults;
    int num_children;
    float total_cost;
} guest_t;

int main() {
    // Create an array of 100 guests
    guest_t guests[100];

    // Initialize the guests array
    for (int i = 0; i < 100; i++) {
        strcpy(guests[i].name, "");
        strcpy(guests[i].address, "");
        strcpy(guests[i].phone, "");
        strcpy(guests[i].email, "");
        strcpy(guests[i].check_in, "");
        strcpy(guests[i].check_out, "");
        guests[i].room_number = 0;
        guests[i].num_adults = 0;
        guests[i].num_children = 0;
        guests[i].total_cost = 0.0;
    }

    // Get the number of guests from the user
    int num_guests;
    printf("Enter the number of guests: ");
    scanf("%d", &num_guests);

    // Get the information for each guest
    for (int i = 0; i < num_guests; i++) {
        printf("Enter the guest's name: ");
        scanf("%s", guests[i].name);

        printf("Enter the guest's address: ");
        scanf("%s", guests[i].address);

        printf("Enter the guest's phone number: ");
        scanf("%s", guests[i].phone);

        printf("Enter the guest's email address: ");
        scanf("%s", guests[i].email);

        printf("Enter the guest's check-in date: ");
        scanf("%s", guests[i].check_in);

        printf("Enter the guest's check-out date: ");
        scanf("%s", guests[i].check_out);

        printf("Enter the guest's room number: ");
        scanf("%d", &guests[i].room_number);

        printf("Enter the number of adults in the guest's party: ");
        scanf("%d", &guests[i].num_adults);

        printf("Enter the number of children in the guest's party: ");
        scanf("%d", &guests[i].num_children);

        // Calculate the total cost of the guest's stay
        guests[i].total_cost = 100.0 * (guests[i].num_adults + guests[i].num_children);
    }

    // Print the information for each guest
    for (int i = 0; i < num_guests; i++) {
        printf("\nGuest %d:\n", i + 1);
        printf("Name: %s\n", guests[i].name);
        printf("Address: %s\n", guests[i].address);
        printf("Phone: %s\n", guests[i].phone);
        printf("Email: %s\n", guests[i].email);
        printf("Check-in: %s\n", guests[i].check_in);
        printf("Check-out: %s\n", guests[i].check_out);
        printf("Room number: %d\n", guests[i].room_number);
        printf("Number of adults: %d\n", guests[i].num_adults);
        printf("Number of children: %d\n", guests[i].num_children);
        printf("Total cost: $%.2f\n", guests[i].total_cost);
    }

    return 0;
}