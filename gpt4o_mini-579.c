//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CLIENTS 100
#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int room_number;
    time_t check_in;
    time_t check_out;
    int is_checked_in;
} Client;

typedef struct {
    int room_number;
    char type[30];
    float price;
    int is_available;
} Room;

Client clients[MAX_CLIENTS];
Room rooms[MAX_ROOMS];
int client_count = 0;
int room_count = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        strcpy(rooms[i].type, (i % 2 == 0) ? "Cyber Suite" : "Neo Pod");
        rooms[i].price = (i % 2 == 0) ? 150.0f : 75.0f;
        rooms[i].is_available = 1; // all rooms available initially
    }
    room_count = MAX_ROOMS;
}

void list_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < room_count; i++) {
        if (rooms[i].is_available) {
            printf("Room %d: %s, Price: $%.2f\n", rooms[i].room_number, rooms[i].type, rooms[i].price);
        }
    }
}

void check_in() {
    char client_name[MAX_NAME_LENGTH];
    int room_number;

    printf("\nEnter Client Name: ");
    scanf("%s", client_name);
    list_rooms();
    printf("Select Room Number for check-in: ");
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > room_count || !rooms[room_number - 1].is_available) {
        printf("Invalid room number or room is not available!\n");
        return;
    }

    strcpy(clients[client_count].name, client_name);
    clients[client_count].room_number = room_number;
    clients[client_count].check_in = time(NULL);
    clients[client_count].is_checked_in = 1;

    rooms[room_number - 1].is_available = 0; // mark room as occupied
    client_count++;
    printf("Check-in successful for %s in Room %d.\n", client_name, room_number);
}

void check_out() {
    char client_name[MAX_NAME_LENGTH];
    printf("\nEnter Client Name for check-out: ");
    scanf("%s", client_name);

    for (int i = 0; i < client_count; i++) {
        if (strcmp(clients[i].name, client_name) == 0 && clients[i].is_checked_in) {
            printf("Check-out Successful for %s from Room %d.\n", client_name, clients[i].room_number);
            rooms[clients[i].room_number - 1].is_available = 1; // mark room as available
            clients[i].is_checked_in = 0; // mark client as checked out
            return;
        }
    }
    printf("Client not found or not checked in!\n");
}

void list_clients() {
    printf("\nCurrent Clients:\n");
    for (int i = 0; i < client_count; i++) {
        if (clients[i].is_checked_in) {
            printf("Client: %s, Room: %d\n", clients[i].name, clients[i].room_number);
        }
    }
}

void cyber_hotel_menu() {
    int choice;
    while (1) {
        printf("\n--- Cyber Hotel Management System ---\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. List Rooms\n");
        printf("4. List Current Clients\n");
        printf("5. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                check_in();
                break;
            case 2:
                check_out();
                break;
            case 3:
                list_rooms();
                break;
            case 4:
                list_clients();
                break;
            case 5:
                printf("Exiting Cyber Hotel Management System...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    initialize_rooms();
    cyber_hotel_menu();
    return 0;
}