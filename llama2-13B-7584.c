//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

// Structure to store guest information
typedef struct {
    char name[50];
    char surname[50];
    int checkin_date;
    int checkout_date;
    int room_number;
} guest_t;

// Function to initialize guest data
void init_guests(void) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        guest_t *g = (guest_t *)malloc(sizeof(guest_t));
        strcpy(g->name, "Unnamed Guest");
        strcpy(g->surname, "");
        g->checkin_date = time(NULL);
        g->checkout_date = g->checkin_date + 2; // 2 days stay by default
        g->room_number = rand() % MAX_ROOMS;
        print_guest(g);
    }
}

// Function to print guest information
void print_guest(guest_t *g) {
    printf("Guest: %s %s, check-in: %d, check-out: %d, room: %d\n",
           g->name, g->surname, g->checkin_date, g->checkout_date, g->room_number);
}

// Function to check if a room is available
int check_room_availability(int room_number) {
    if (room_number < 0 || room_number >= MAX_ROOMS) {
        return 0;
    }
    return 1;
}

// Function to check if a guest is checking in
int check_in_availability(guest_t *g) {
    if (g->checkin_date > time(NULL)) {
        return 0;
    }
    return 1;
}

// Function to check if a guest is checking out
int check_out_availability(guest_t *g) {
    if (g->checkout_date < time(NULL)) {
        return 0;
    }
    return 1;
}

// Function to book a room for a guest
void book_room(guest_t *g) {
    int room_number = rand() % MAX_ROOMS;
    if (!check_room_availability(room_number)) {
        printf("No rooms available\n");
        return;
    }
    g->room_number = room_number;
    print_guest(g);
}

// Function to check if a guest has checked in
int has_checked_in(guest_t *g) {
    return g->checkin_date <= time(NULL);
}

// Function to check if a guest has checked out
int has_checked_out(guest_t *g) {
    return g->checkout_date >= time(NULL);
}

int main() {
    srand(time(NULL)); // seed the random number generator
    init_guests();

    while (1) {
        system("cls"); // clear the screen

        // display a list of available rooms
        printf("Available Rooms: \n");
        for (int i = 0; i < MAX_ROOMS; i++) {
            if (check_room_availability(i)) {
                printf(" %d", i);
            }
        }

        // ask the user to book a room
        printf("Enter the number of the room you would like to book: ");
        int room_number;
        scanf("%d", &room_number);

        // book the room if it's available
        if (check_room_availability(room_number)) {
            book_room(NULL);
        } else {
            printf("No rooms available with that number\n");
        }

        // display a list of checked-in guests
        printf("Checked-in Guests: \n");
        for (int i = 0; i < MAX_GUESTS; i++) {
            guest_t *g = (guest_t *)malloc(sizeof(guest_t));
            strcpy(g->name, "Guest");
            strcpy(g->surname, "");
            g->checkin_date = time(NULL);
            g->checkout_date = g->checkin_date + 2; // 2 days stay by default
            g->room_number = rand() % MAX_ROOMS;
            print_guest(g);
        }

        // ask the user to check a guest out
        printf("Enter the number of the guest you would like to check out: ");
        int guest_number;
        scanf("%d", &guest_number);

        // check the guest out if they have stayed for at least 2 days
        if (has_checked_in(guest_number) && has_checked_out(guest_number)) {
            guest_t *g = (guest_t *)malloc(sizeof(guest_t));
            strcpy(g->name, "Guest");
            strcpy(g->surname, "");
            g->checkin_date = time(NULL);
            g->checkout_date = g->checkin_date + 2; // 2 days stay by default
            g->room_number = rand() % MAX_ROOMS;
            print_guest(g);
        }
    }

    return 0;
}