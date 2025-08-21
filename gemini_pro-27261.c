//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures
typedef struct Guest {
    char name[50];
    char address[100];
    char phone[20];
    int room_number;
    int nights;
    float bill;
} Guest;

typedef struct Hotel {
    char name[50];
    char address[100];
    char phone[20];
    int num_rooms;
    int num_guests;
    Guest guests[100];
} Hotel;

// Functions
void check_in(Hotel *hotel, Guest guest) {
    // Check if the hotel is full
    if (hotel->num_guests == hotel->num_rooms) {
        printf("Sorry, the hotel is full. Please try again later.\n");
        return;
    }

    // Check if the guest is already checked in
    for (int i = 0; i < hotel->num_guests; i++) {
        if (strcmp(guest.name, hotel->guests[i].name) == 0) {
            printf("Sorry, you are already checked in.\n");
            return;
        }
    }

    // Add the guest to the hotel
    hotel->guests[hotel->num_guests] = guest;
    hotel->num_guests++;

    // Print a welcome message
    printf("Welcome to the %s Hotel, %s!\n", hotel->name, guest.name);
}

void check_out(Hotel *hotel, char *name) {
    // Find the guest
    int index = -1;
    for (int i = 0; i < hotel->num_guests; i++) {
        if (strcmp(name, hotel->guests[i].name) == 0) {
            index = i;
            break;
        }
    }

    // If the guest was not found, print an error message
    if (index == -1) {
        printf("Sorry, you are not checked in.\n");
        return;
    }

    // Remove the guest from the hotel
    for (int i = index; i < hotel->num_guests - 1; i++) {
        hotel->guests[i] = hotel->guests[i + 1];
    }
    hotel->num_guests--;

    // Print a goodbye message
    printf("Goodbye, %s! We hope you had a pleasant stay.\n", name);
}

void print_guests(Hotel *hotel) {
    printf("Guests:\n");
    for (int i = 0; i < hotel->num_guests; i++) {
        printf("%s\n", hotel->guests[i].name);
    }
}

int main() {
    // Create a hotel
    Hotel hotel = {
        .name = "The Silly Hotel",
        .address = "123 Main Street",
        .phone = "555-123-4567",
        .num_rooms = 100,
        .num_guests = 0,
    };

    // Create some guests
    Guest guest1 = {
        .name = "Homer Simpson",
        .address = "742 Evergreen Terrace",
        .phone = "555-123-4568",
        .room_number = 101,
        .nights = 3,
        .bill = 0.0f,
    };

    Guest guest2 = {
        .name = "Bart Simpson",
        .address = "742 Evergreen Terrace",
        .phone = "555-123-4569",
        .room_number = 102,
        .nights = 2,
        .bill = 0.0f,
    };

    Guest guest3 = {
        .name = "Lisa Simpson",
        .address = "742 Evergreen Terrace",
        .phone = "555-123-4570",
        .room_number = 103,
        .nights = 1,
        .bill = 0.0f,
    };

    // Check in the guests
    check_in(&hotel, guest1);
    check_in(&hotel, guest2);
    check_in(&hotel, guest3);

    // Print the guests
    print_guests(&hotel);

    // Check out the guests
    check_out(&hotel, "Homer Simpson");
    check_out(&hotel, "Bart Simpson");
    check_out(&hotel, "Lisa Simpson");

    // Print the guests
    print_guests(&hotel);

    return 0;
}