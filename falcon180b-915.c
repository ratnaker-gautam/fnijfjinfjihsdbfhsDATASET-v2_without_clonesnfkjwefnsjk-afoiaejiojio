//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int age;
    char address[100];
    char phone[15];
} customer;

typedef struct {
    int room_no;
    char type[20];
    int price;
    int available;
} room;

void main() {
    int choice, room_no, i;
    char ch;
    customer cust[MAX_CUSTOMERS];
    room room_details[MAX_ROOMS];

    //initialize all rooms as available
    for(i=0; i<MAX_ROOMS; i++) {
        room_details[i].available = 1;
    }

    while(1) {
        printf("\n\nHOTEL MANAGEMENT SYSTEM\n");
        printf("1. Customer Registration\n");
        printf("2. Room Booking\n");
        printf("3. Room Cancellation\n");
        printf("4. View Room Details\n");
        printf("5. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("\nEnter customer details:\n");
                scanf("%s %d %s %s", cust[0].name, &cust[0].age, cust[0].address, cust[0].phone);
                printf("\nCustomer registered successfully!\n");
                break;

            case 2:
                printf("\nEnter room number: ");
                scanf("%d", &room_no);

                if(room_details[room_no-1].available == 0) {
                    printf("\nSorry, room is not available.\n");
                } else {
                    printf("\nEnter room type: ");
                    scanf("%s", room_details[room_no-1].type);
                    printf("Enter room price: ");
                    scanf("%d", &room_details[room_no-1].price);
                    printf("\nRoom booked successfully!\n");
                }
                break;

            case 3:
                printf("\nEnter room number to cancel: ");
                scanf("%d", &room_no);

                if(room_details[room_no-1].available == 0) {
                    printf("\nSorry, room is not available.\n");
                } else {
                    room_details[room_no-1].available = 1;
                    printf("\nRoom cancelled successfully!\n");
                }
                break;

            case 4:
                printf("\nEnter room number to view details: ");
                scanf("%d", &room_no);

                if(room_details[room_no-1].available == 0) {
                    printf("\nSorry, room is not available.\n");
                } else {
                    printf("\nRoom Number: %d\n", room_no);
                    printf("Room Type: %s\n", room_details[room_no-1].type);
                    printf("Room Price: %d\n", room_details[room_no-1].price);
                }
                break;

            case 5:
                exit(0);

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

        printf("\nDo you want to continue? (y/n): ");
        ch = getchar();
        if(ch == 'n') {
            exit(0);
        }
    }
}