//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a guest
struct guest {
    char name[50];
    int room_number;
    int days_staying;
};

// Define the structure for a hotel
struct hotel {
    int num_rooms;
    struct guest guests[10];
};

// Function to add a guest to the hotel
void add_guest(struct hotel *hotel, char *name, int room_number, int days_staying) {
    // Check if the room is available
    if (hotel->num_rooms <= 0) {
        printf("Sorry, all rooms are full!\n");
        return;
    }
    
    // Create a new guest
    struct guest new_guest;
    strcpy(new_guest.name, name);
    new_guest.room_number = room_number;
    new_guest.days_staying = days_staying;
    
    // Update the number of available rooms
    hotel->num_rooms--;
    
    // Add the guest to the list
    int i;
    for (i = 0; i < hotel->num_rooms; i++) {
        if (hotel->guests[i].room_number == -1) {
            hotel->guests[i] = new_guest;
            break;
        }
    }
    
    // If all rooms are full, return an error message
    if (i == hotel->num_rooms) {
        printf("Sorry, all rooms are full!\n");
        return;
    }
    
    // Print the guest's information
    printf("Welcome %s! Your room number is %d and you will be staying for %d days.\n", name, room_number, days_staying);
}

// Function to remove a guest from the hotel
void remove_guest(struct hotel *hotel, char *name) {
    // Check if the guest exists
    int i;
    for (i = 0; i < hotel->num_rooms; i++) {
        if (strcmp(hotel->guests[i].name, name) == 0) {
            // Update the number of available rooms
            hotel->num_rooms++;
            
            // Remove the guest from the list
            int j;
            for (j = i; j < hotel->num_rooms; j++) {
                hotel->guests[j] = hotel->guests[j + 1];
            }
            
            return;
        }
    }
    
    // If the guest does not exist, print an error message
    printf("Sorry, we do not have any guests named %s.\n", name);
}

// Function to display the hotel's information
void display_hotel(struct hotel *hotel) {
    int i;
    printf("Hotel Information:\n");
    printf("Number of rooms: %d\n", hotel->num_rooms);
    printf("Guests:\n");
    for (i = 0; i < hotel->num_rooms; i++) {
        printf("Guest %d:\n", i + 1);
        printf("Name: %s\n", hotel->guests[i].name);
        printf("Room number: %d\n", hotel->guests[i].room_number);
        printf("Days staying: %d\n", hotel->guests[i].days_staying);
        printf("\n");
    }
}

int main() {
    struct hotel hotel;
    hotel.num_rooms = 5;
    
    // Add guests to the hotel
    add_guest(&hotel, "John Doe", 101, 3);
    add_guest(&hotel, "Jane Smith", 102, 2);
    add_guest(&hotel, "Bob Johnson", 103, 1);
    add_guest(&hotel, "Alice Williams", 104, 4);
    add_guest(&hotel, "Charlie Brown", 105, 2);
    
    // Display the hotel's information
    display_hotel(&hotel);
    
    // Remove a guest from the hotel
    remove_guest(&hotel, "Bob Johnson");
    
    // Display the updated hotel's information
    display_hotel(&hotel);
    
    return 0;
}