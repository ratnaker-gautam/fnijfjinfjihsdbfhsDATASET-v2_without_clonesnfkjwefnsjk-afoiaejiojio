//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store guest information
typedef struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char check_in[20];
    char check_out[20];
    int room_number;
    float bill_amount;
} guest;

// Function to display the main menu
void display_menu() {
    printf("=======================================================================\n");
    printf("** Welcome to the Hotel Management System **\n");
    printf("=======================================================================\n");
    printf("1. Add a new guest\n");
    printf("2. Search for a guest\n");
    printf("3. Check in a guest\n");
    printf("4. Check out a guest\n");
    printf("5. Generate a bill for a guest\n");
    printf("6. Exit\n");
    printf("=======================================================================\n");
    printf("Enter your choice: ");
}

// Function to add a new guest
void add_guest(guest *guests, int *num_guests) {
    printf("Enter guest name: ");
    scanf(" %49[^\n]", guests[*num_guests].name);
    printf("Enter guest address: ");
    scanf(" %99[^\n]", guests[*num_guests].address);
    printf("Enter guest phone number: ");
    scanf(" %19[^\n]", guests[*num_guests].phone);
    printf("Enter guest email address: ");
    scanf(" %49[^\n]", guests[*num_guests].email);
    printf("Enter guest check-in date (dd/mm/yyyy): ");
    scanf(" %19[^\n]", guests[*num_guests].check_in);
    printf("Enter guest check-out date (dd/mm/yyyy): ");
    scanf(" %19[^\n]", guests[*num_guests].check_out);
    printf("Enter guest room number: ");
    scanf("%d", &guests[*num_guests].room_number);
    printf("Enter guest bill amount: ");
    scanf("%f", &guests[*num_guests].bill_amount);
    (*num_guests)++;
}

// Function to search for a guest
void search_guest(guest *guests, int num_guests) {
    char name[50];
    printf("Enter guest name: ");
    scanf(" %49[^\n]", name);
    for (int i = 0; i < num_guests; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            printf("Guest found!\n");
            printf("Name: %s\n", guests[i].name);
            printf("Address: %s\n", guests[i].address);
            printf("Phone: %s\n", guests[i].phone);
            printf("Email: %s\n", guests[i].email);
            printf("Check-in: %s\n", guests[i].check_in);
            printf("Check-out: %s\n", guests[i].check_out);
            printf("Room number: %d\n", guests[i].room_number);
            printf("Bill amount: %.2f\n", guests[i].bill_amount);
            return;
        }
    }
    printf("Guest not found!\n");
}

// Function to check in a guest
void check_in_guest(guest *guests, int num_guests) {
    char name[50];
    printf("Enter guest name: ");
    scanf(" %49[^\n]", name);
    for (int i = 0; i < num_guests; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            if (strlen(guests[i].check_in) == 0) {
                printf("Enter guest check-in date (dd/mm/yyyy): ");
                scanf(" %19[^\n]", guests[i].check_in);
                printf("Guest checked in successfully!\n");
                return;
            } else {
                printf("Guest already checked in!\n");
                return;
            }
        }
    }
    printf("Guest not found!\n");
}

// Function to check out a guest
void check_out_guest(guest *guests, int num_guests) {
    char name[50];
    printf("Enter guest name: ");
    scanf(" %49[^\n]", name);
    for (int i = 0; i < num_guests; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            if (strlen(guests[i].check_out) == 0) {
                printf("Enter guest check-out date (dd/mm/yyyy): ");
                scanf(" %19[^\n]", guests[i].check_out);
                printf("Guest checked out successfully!\n");
                return;
            } else {
                printf("Guest already checked out!\n");
                return;
            }
        }
    }
    printf("Guest not found!\n");
}

// Function to generate a bill for a guest
void generate_bill(guest *guests, int num_guests) {
    char name[50];
    printf("Enter guest name: ");
    scanf(" %49[^\n]", name);
    for (int i = 0; i < num_guests; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            printf("Guest bill:\n");
            printf("Name: %s\n", guests[i].name);
            printf("Room number: %d\n", guests[i].room_number);
            printf("Bill amount: %.2f\n", guests[i].bill_amount);
            return;
        }
    }
    printf("Guest not found!\n");
}

int main() {
    // Array of guests
    guest guests[100];

    // Number of guests
    int num_guests = 0;

    // Main loop
    int choice;
    do {
        display_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_guest(guests, &num_guests);
                break;
            case 2:
                search_guest(guests, num_guests);
                break;
            case 3:
                check_in_guest(guests, num_guests);
                break;
            case 4:
                check_out_guest(guests, num_guests);
                break;
            case 5:
                generate_bill(guests, num_guests);
                break;
            case 6:
                printf("Exiting the Hotel Management System...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}