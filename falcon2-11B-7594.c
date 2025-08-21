//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int checkin_date;
    int checkout_date;
} Guest;

typedef struct room {
    char room_number[10];
    char room_type[20];
    int price;
    int available;
} Room;

int main() {
    Guest guests[10];
    Room rooms[10];
    int n_guests = 0;
    int n_rooms = 0;
    int choice;
    int index;

    // Initialize guests and rooms
    for (int i = 0; i < 10; i++) {
        strcpy(guests[i].name, "Guest ");
        strcpy(guests[i].address, "");
        strcpy(guests[i].phone, "");
        strcpy(guests[i].email, "");
        guests[i].checkin_date = 0;
        guests[i].checkout_date = 0;
    }
    for (int i = 0; i < 10; i++) {
        strcpy(rooms[i].room_number, "Room ");
        strcpy(rooms[i].room_type, "");
        rooms[i].price = 0;
        rooms[i].available = 1;
    }

    // Menu
    printf("Welcome to the Hotel Management System!\n");
    printf("1. Add a guest\n");
    printf("2. View all guests\n");
    printf("3. Check in a guest\n");
    printf("4. Check out a guest\n");
    printf("5. View all rooms\n");
    printf("6. Add a room\n");
    printf("7. Remove a guest\n");
    printf("8. Remove a room\n");
    printf("9. Print report\n");
    printf("10. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Loop until exit
    while (choice!= 10) {
        switch (choice) {
            case 1:
                printf("Enter guest name: ");
                fgets(guests[n_guests].name, sizeof(guests[n_guests].name), stdin);
                printf("Enter guest address: ");
                fgets(guests[n_guests].address, sizeof(guests[n_guests].address), stdin);
                printf("Enter guest phone number: ");
                fgets(guests[n_guests].phone, sizeof(guests[n_guests].phone), stdin);
                printf("Enter guest email address: ");
                fgets(guests[n_guests].email, sizeof(guests[n_guests].email), stdin);
                printf("Enter guest checkin date: ");
                scanf("%d", &guests[n_guests].checkin_date);
                printf("Enter guest checkout date: ");
                scanf("%d", &guests[n_guests].checkout_date);
                n_guests++;
                break;
            case 2:
                printf("Guest list:\n");
                for (int i = 0; i < n_guests; i++) {
                    printf("%d. %s (%s, %s) - %s\n", i + 1, guests[i].name, guests[i].address, guests[i].phone, guests[i].checkin_date == 0? "Not checked in" : guests[i].checkout_date == 0? "Checked in" : "Checked out");
                }
                break;
            case 3:
                printf("Enter guest ID: ");
                scanf("%d", &index);
                if (index > n_guests - 1 || index < 0) {
                    printf("Invalid guest ID!\n");
                } else {
                    printf("Enter guest checkin date: ");
                    scanf("%d", &guests[index].checkin_date);
                    printf("Enter guest checkout date: ");
                    scanf("%d", &guests[index].checkout_date);
                }
                break;
            case 4:
                printf("Enter guest ID: ");
                scanf("%d", &index);
                if (index > n_guests - 1 || index < 0) {
                    printf("Invalid guest ID!\n");
                } else {
                    printf("Enter guest checkin date: ");
                    scanf("%d", &guests[index].checkin_date);
                    printf("Enter guest checkout date: ");
                    scanf("%d", &guests[index].checkout_date);
                }
                break;
            case 5:
                printf("Room list:\n");
                for (int i = 0; i < n_rooms; i++) {
                    printf("%d. %s (%s) - $%d\n", i + 1, rooms[i].room_number, rooms[i].room_type, rooms[i].price);
                }
                break;
            case 6:
                printf("Enter room number: ");
                fgets(rooms[n_rooms].room_number, sizeof(rooms[n_rooms].room_number), stdin);
                printf("Enter room type: ");
                fgets(rooms[n_rooms].room_type, sizeof(rooms[n_rooms].room_type), stdin);
                printf("Enter room price: ");
                scanf("%d", &rooms[n_rooms].price);
                n_rooms++;
                break;
            case 7:
                printf("Enter guest ID: ");
                scanf("%d", &index);
                if (index > n_guests - 1 || index < 0) {
                    printf("Invalid guest ID!\n");
                } else {
                    printf("Guest %d removed\n", index + 1);
                    for (int i = index; i < n_guests - 1; i++) {
                        strcpy(guests[i].name, guests[i + 1].name);
                        strcpy(guests[i].address, guests[i + 1].address);
                        strcpy(guests[i].phone, guests[i + 1].phone);
                        strcpy(guests[i].email, guests[i + 1].email);
                        guests[i].checkin_date = guests[i + 1].checkin_date;
                        guests[i].checkout_date = guests[i + 1].checkout_date;
                    }
                    n_guests--;
                }
                break;
            case 8:
                printf("Enter room ID: ");
                scanf("%d", &index);
                if (index > n_rooms - 1 || index < 0) {
                    printf("Invalid room ID!\n");
                } else {
                    printf("Room %d removed\n", index + 1);
                    for (int i = index; i < n_rooms - 1; i++) {
                        strcpy(rooms[i].room_number, rooms[i + 1].room_number);
                        strcpy(rooms[i].room_type, rooms[i + 1].room_type);
                        rooms[i].price = rooms[i + 1].price;
                        rooms[i].available = rooms[i + 1].available;
                    }
                    n_rooms--;
                }
                break;
            case 9:
                printf("Room report:\n");
                printf("Available rooms:\n");
                for (int i = 0; i < n_rooms; i++) {
                    if (rooms[i].available) {
                        printf("%d. %s (%s) - $%d\n", i + 1, rooms[i].room_number, rooms[i].room_type, rooms[i].price);
                    }
                }
                break;
        }

        printf("Enter your choice: ");
        scanf("%d", &choice);
    }

    return 0;
}