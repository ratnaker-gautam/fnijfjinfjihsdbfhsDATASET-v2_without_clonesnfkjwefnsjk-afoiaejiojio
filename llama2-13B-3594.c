//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10

// Structure to store guest information
typedef struct {
    char name[50];
    char kingdom[50];
    int arrival_date;
    int departure_date;
    int room_number;
} guest_t;

// Structure to store room information
typedef struct {
    char name[50];
    int capacity;
    int availability;
} room_t;

// Global variables
guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

// Function to add a guest to the hotel
void add_guest(char *name, char *kingdom, int arrival_date, int departure_date, int room_number) {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) != 0) {
            break;
        }
    }

    if (i == MAX_GUESTS) {
        printf("The hotel is full. Please come back another day.\n");
        return;
    }

    strcpy(guests[i].name, name);
    strcpy(guests[i].kingdom, kingdom);
    guests[i].arrival_date = arrival_date;
    guests[i].departure_date = departure_date;
    guests[i].room_number = room_number;

    printf("Welcome, %s of %s! You have been assigned room %d.\n", name, kingdom, room_number);
}

// Function to check availability of a room
int check_availability(int room_number) {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].availability == 1) {
            return 1;
        }
    }

    return 0;
}

// Function to assign a room to a guest
void assign_room(int room_number) {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_number == 0) {
            break;
        }
    }

    if (i == MAX_GUESTS) {
        printf("All rooms are occupied. Please come back another day.\n");
        return;
    }

    guests[i].room_number = room_number;
    rooms[room_number - 1].availability = 0;

    printf("You have been assigned room %d. Enjoy your stay!\n", room_number);
}

// Function to display the guest list
void display_guest_list() {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        printf("%d. %s of %s (%d - %d)\n", i + 1, guests[i].name, guests[i].kingdom, guests[i].arrival_date, guests[i].departure_date);
    }
}

int main() {
    int choice;

    // Initialize guest and room information
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].kingdom[0] = '\0';
        guests[i].arrival_date = 0;
        guests[i].departure_date = 0;
        guests[i].room_number = 0;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].capacity = 0;
        rooms[i].availability = 1;
    }

    // Main loop
    do {
        printf("Welcome to the kingdom's finest hotel!\n");
        printf("Please enter your name: ");
        char name[50];
        scanf("%s", name);

        printf("Please enter your kingdom: ");
        char kingdom[50];
        scanf("%s", kingdom);

        int arrival_date, departure_date;
        printf("Please enter your arrival and departure dates (mm/dd/yyyy): ");
        scanf("%d%d%d%d", &arrival_date, &departure_date);

        int room_number;
        printf("Please enter your room preference (1-10): ");
        scanf("%d", &room_number);

        add_guest(name, kingdom, arrival_date, departure_date, room_number);

        display_guest_list();

        printf("Would you like to add another guest? (y/n): ");
        char response[1];
        scanf("%c", response);

        if (response[0] == 'n') {
            break;
        }

    } while (1);

    return 0;
}