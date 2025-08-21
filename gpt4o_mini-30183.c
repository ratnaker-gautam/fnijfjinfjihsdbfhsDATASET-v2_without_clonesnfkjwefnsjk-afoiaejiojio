//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: synchronous
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int room_number;
    char type[20]; // e.g., Single, Double
    int is_booked;
} Room;

typedef struct {
    int customer_id;
    char name[50];
    int room_number;
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int total_rooms = 0;
int total_customers = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_booked = 0;
        if (i % 2 == 0) // Even rooms are "Single"
            strcpy(rooms[i].type, "Single");
        else // Odd rooms are "Double"
            strcpy(rooms[i].type, "Double");
        total_rooms++;
    }
}

void view_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < total_rooms; i++) {
        if (!rooms[i].is_booked) {
            printf("Room Number: %d, Type: %s\n", rooms[i].room_number, rooms[i].type);
        }
    }
}

void book_room() {
    int room_num, customer_id;
    char customer_name[50];

    printf("Enter Customer ID: ");
    scanf("%d", &customer_id);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]s", customer_name); // Read string with spaces

    printf("Enter Room Number to Book: ");
    scanf("%d", &room_num);

    if (room_num < 1 || room_num > total_rooms || rooms[room_num - 1].is_booked) {
        printf("Room is not available or does not exist.\n");
        return;
    }

    rooms[room_num - 1].is_booked = 1;
    customers[total_customers].customer_id = customer_id;
    strcpy(customers[total_customers].name, customer_name);
    customers[total_customers].room_number = room_num;
    total_customers++;

    printf("Room booked successfully for %s (ID: %d).\n", customer_name, customer_id);
}

void view_customers() {
    printf("\nCustomers:\n");
    for (int i = 0; i < total_customers; i++) {
        printf("Customer ID: %d, Name: %s, Room Number: %d\n", 
               customers[i].customer_id, 
               customers[i].name, 
               customers[i].room_number);
    }
}

void check_out() {
    int room_num;
    printf("Enter Room Number to Check Out: ");
    scanf("%d", &room_num);

    if (room_num < 1 || room_num > total_rooms || !rooms[room_num - 1].is_booked) {
        printf("Room is not booked or does not exist.\n");
        return;
    }

    rooms[room_num - 1].is_booked = 0;
    printf("Checked out successfully from room %d.\n", room_num);
}

int main() {
    int choice;
    initialize_rooms();

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. View Rooms\n");
        printf("2. Book Room\n");
        printf("3. View Customers\n");
        printf("4. Check Out\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                view_rooms();
                break;
            case 2:
                book_room();
                break;
            case 3:
                view_customers();
                break;
            case 4:
                check_out();
                break;
            case 5:
                printf("Exiting the system.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}