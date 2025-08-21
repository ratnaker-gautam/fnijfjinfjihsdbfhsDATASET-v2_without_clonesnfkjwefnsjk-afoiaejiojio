//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store hotel information
typedef struct Hotel {
    char name[50];
    char address[100];
    int num_rooms;
    int num_occupied;
    float price;
} Hotel;

// Array of hotels
Hotel hotels[10];

// Function to initialize the hotel array
void init_hotels() {
    strcpy(hotels[0].name, "Grand Hyatt");
    strcpy(hotels[0].address, "123 Main Street");
    hotels[0].num_rooms = 500;
    hotels[0].num_occupied = 250;
    hotels[0].price = 200.00;

    strcpy(hotels[1].name, "Marriott");
    strcpy(hotels[1].address, "456 Elm Street");
    hotels[1].num_rooms = 300;
    hotels[1].num_occupied = 150;
    hotels[1].price = 150.00;

    strcpy(hotels[2].name, "Hilton");
    strcpy(hotels[2].address, "789 Oak Street");
    hotels[2].num_rooms = 200;
    hotels[2].num_occupied = 100;
    hotels[2].price = 100.00;
}

// Function to print the hotel array
void print_hotels() {
    for (int i = 0; i < 10; i++) {
        printf("%s\n", hotels[i].name);
        printf("%s\n", hotels[i].address);
        printf("%d\n", hotels[i].num_rooms);
        printf("%d\n", hotels[i].num_occupied);
        printf("%.2f\n", hotels[i].price);
        printf("\n");
    }
}

// Function to add a new hotel to the array
void add_hotel() {
    char name[50];
    char address[100];
    int num_rooms;
    int num_occupied;
    float price;

    printf("Enter hotel name: ");
    scanf("%s", name);

    printf("Enter hotel address: ");
    scanf("%s", address);

    printf("Enter number of rooms: ");
    scanf("%d", &num_rooms);

    printf("Enter number of occupied rooms: ");
    scanf("%d", &num_occupied);

    printf("Enter price per night: ");
    scanf("%f", &price);

    strcpy(hotels[9].name, name);
    strcpy(hotels[9].address, address);
    hotels[9].num_rooms = num_rooms;
    hotels[9].num_occupied = num_occupied;
    hotels[9].price = price;
}

// Function to search for a hotel by name
void search_hotel() {
    char name[50];

    printf("Enter hotel name: ");
    scanf("%s", name);

    for (int i = 0; i < 10; i++) {
        if (strcmp(hotels[i].name, name) == 0) {
            printf("Hotel found:\n");
            printf("%s\n", hotels[i].name);
            printf("%s\n", hotels[i].address);
            printf("%d\n", hotels[i].num_rooms);
            printf("%d\n", hotels[i].num_occupied);
            printf("%.2f\n", hotels[i].price);
            printf("\n");
            return;
        }
    }

    printf("Hotel not found.\n");
}

// Function to main menu
void main_menu() {
    int choice;

    do {
        printf("Welcome to the Hotel Management System\n");
        printf("1. Print hotel list\n");
        printf("2. Add a new hotel\n");
        printf("3. Search for a hotel\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                print_hotels();
                break;
            case 2:
                add_hotel();
                break;
            case 3:
                search_hotel();
                break;
            case 4:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 4);
}

int main() {
    // Initialize the hotel array
    init_hotels();

    // Display the main menu
    main_menu();

    return 0;
}