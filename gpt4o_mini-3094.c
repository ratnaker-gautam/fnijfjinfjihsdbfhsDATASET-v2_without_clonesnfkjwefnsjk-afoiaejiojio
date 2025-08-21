//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold guest information
typedef struct {
    int id;
    char name[50];
    char phone[15];
    int room_no;
} Guest;

// Structure to hold room information
typedef struct {
    int room_no;
    int is_available; // 1 for available, 0 for not available
} Room;

// Number of rooms
#define MAX_ROOMS 10
#define MAX_GUESTS 100

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
int guest_count = 0;

// Function Prototypes
void initialize_rooms();
void add_guest();
void list_guests();
void check_availability();
void book_room();
int find_guest(int id);
void display_menu();

int main() {
    initialize_rooms();
    int choice;

    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add_guest(); break;
            case 2: list_guests(); break;
            case 3: check_availability(); break;
            case 4: book_room(); break;
            case 5: printf("Exiting the hotel management system.\n"); break;
            default: printf("Invalid choice! Please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].is_available = 1; // All rooms available initially
    }
}

void add_guest() {
    if (guest_count >= MAX_GUESTS) {
        printf("Cannot add more guests. Guest capacity reached.\n");
        return;
    }
    
    Guest new_guest;
    printf("Enter Guest ID: ");
    scanf("%d", &new_guest.id);
    printf("Enter Guest Name: ");
    getchar(); // to consume newline left by previous input
    fgets(new_guest.name, sizeof(new_guest.name), stdin);
    new_guest.name[strcspn(new_guest.name, "\n")] = '\0'; // remove newline
    printf("Enter Guest Phone: ");
    fgets(new_guest.phone, sizeof(new_guest.phone), stdin);
    new_guest.phone[strcspn(new_guest.phone, "\n")] = '\0'; // remove newline

    guests[guest_count++] = new_guest;
    printf("Guest added successfully!\n");
}

void list_guests() {
    if (guest_count == 0) {
        printf("No guests have been added yet.\n");
        return;
    }

    printf("List of Guests:\n");
    for (int i = 0; i < guest_count; i++) {
        printf("ID: %d, Name: %s, Phone: %s, Room No: %d\n", 
            guests[i].id, guests[i].name, guests[i].phone, guests[i].room_no);
    }
}

void check_availability() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_available) {
            printf("Room Number: %d is available.\n", rooms[i].room_no);
        }
    }
}

void book_room() {
    int guest_id;
    printf("Enter Guest ID to book room: ");
    scanf("%d", &guest_id);
    int guest_index = find_guest(guest_id);

    if (guest_index == -1) {
        printf("Guest not found!\n");
        return;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_available) {
            rooms[i].is_available = 0; // Mark room as booked
            guests[guest_index].room_no = rooms[i].room_no; // Assign room to guest
            printf("Room Number %d has been booked for Guest ID %d.\n", rooms[i].room_no, guest_id);
            return;
        }
    }

    printf("No rooms available for booking.\n");
}

int find_guest(int id) {
    for (int i = 0; i < guest_count; i++) {
        if (guests[i].id == id) {
            return i;
        }
    }
    return -1; // Guest not found
}

void display_menu() {
    printf("\n--- Hotel Management System Menu ---\n");
    printf("1. Add Guest\n");
    printf("2. List Guests\n");
    printf("3. Check Room Availability\n");
    printf("4. Book Room\n");
    printf("5. Exit\n");
}