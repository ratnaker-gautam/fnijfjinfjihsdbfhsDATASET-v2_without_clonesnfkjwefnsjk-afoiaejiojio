//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct {
    int room_number;
    char type[20]; // e.g., "Single", "Double", "Suite"
    float price;
    int is_booked; // 0 - not booked, 1 - booked
} Room;

Room hotel_rooms[MAX_ROOMS];
int total_rooms = 0;

void add_room(int room_number, const char *type, float price) {
    if (total_rooms >= MAX_ROOMS) {
        printf("Cannot add more rooms. Room limit reached!\n");
        return;
    }
    
    hotel_rooms[total_rooms].room_number = room_number;
    strcpy(hotel_rooms[total_rooms].type, type);
    hotel_rooms[total_rooms].price = price;
    hotel_rooms[total_rooms].is_booked = 0; // Mark room as available
    total_rooms++;
    
    printf("Room %d of type %s added successfully!\n", room_number, type);
}

void book_room(int room_number) {
    for (int i = 0; i < total_rooms; i++) {
        if (hotel_rooms[i].room_number == room_number) {
            if (hotel_rooms[i].is_booked) {
                printf("Room %d is already booked!\n", room_number);
                return;
            }
            hotel_rooms[i].is_booked = 1;
            printf("Room %d has been successfully booked!\n", room_number);
            return;
        }
    }
    printf("Room %d not found!\n", room_number);
}

void display_rooms() {
    printf("\nRoom Number\tType\t\tPrice\t\tStatus\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < total_rooms; i++) {
        printf("%d\t\t%s\t%.2f\t\t%s\n", 
            hotel_rooms[i].room_number,
            hotel_rooms[i].type,
            hotel_rooms[i].price,
            hotel_rooms[i].is_booked ? "Booked" : "Available");
    }
}

void initialize_rooms() {
    add_room(101, "Single", 50.0);
    add_room(102, "Double", 75.0);
    add_room(103, "Suite", 150.0);
    add_room(104, "Double", 80.0);
}

int main() {
    int choice, room_number;

    initialize_rooms();

    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Add Room\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_rooms();
                break;

            case 2:
                printf("Enter room number to book: ");
                scanf("%d", &room_number);
                book_room(room_number);
                break;

            case 3: {
                int room_no;
                char type[20];
                float price;
                printf("Enter room number: ");
                scanf("%d", &room_no);
                printf("Enter room type: ");
                scanf("%s", type);
                printf("Enter room price: ");
                scanf("%f", &price);
                add_room(room_no, type, price);
                break;
            }

            case 4:
                printf("Exiting the Hotel Management System. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}