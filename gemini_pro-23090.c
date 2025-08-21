//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store hotel data
typedef struct hotel {
    char name[50];
    char location[50];
    int num_rooms;
    float price;
} hotel;

// Function to print hotel data
void print_hotel(hotel h) {
    printf("Name: %s\n", h.name);
    printf("Location: %s\n", h.location);
    printf("Number of rooms: %d\n", h.num_rooms);
    printf("Price: %.2f\n", h.price);
    printf("\n");
}

// Function to compare two hotels based on price
int compare_hotels(const void *a, const void *b) {
    hotel *h1 = (hotel *)a;
    hotel *h2 = (hotel *)b;
    return (h1->price - h2->price);
}

// Main function
int main() {
    // Array of hotels
    hotel hotels[] = {
        {"Hilton", "New York", 500, 250.00},
        {"Marriott", "Los Angeles", 400, 200.00},
        {"Hyatt", "San Francisco", 300, 150.00},
        {"Sheraton", "Chicago", 200, 100.00},
        {"Holiday Inn", "Dallas", 100, 50.00}
    };

    // Number of hotels
    int num_hotels = sizeof(hotels) / sizeof(hotels[0]);

    // Print original list of hotels
    printf("Original list of hotels:\n");
    for (int i = 0; i < num_hotels; i++) {
        print_hotel(hotels[i]);
    }

    // Sort hotels based on price
    qsort(hotels, num_hotels, sizeof(hotel), compare_hotels);

    // Print sorted list of hotels
    printf("\nSorted list of hotels based on price:\n");
    for (int i = 0; i < num_hotels; i++) {
        print_hotel(hotels[i]);
    }

    return 0;
}