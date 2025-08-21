//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: paranoid
/*
 * C Hotel Management System
 * Paranoid Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CUSTOMERS 100
#define MAX_ROOMS 100
#define MAX_BOOKINGS 100

typedef struct {
    int id;
    char name[256];
    char address[256];
    char phone[256];
} Customer;

typedef struct {
    int id;
    int room_number;
    int customer_id;
    time_t check_in;
    time_t check_out;
} Booking;

Customer customers[MAX_CUSTOMERS];
Booking bookings[MAX_BOOKINGS];

int main(void) {
    int i, j;
    char command[256];
    int customer_id, room_number;

    /* Initialize customers and bookings */
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].id = i;
        customers[i].name[0] = '\0';
        customers[i].address[0] = '\0';
        customers[i].phone[0] = '\0';
    }

    for (i = 0; i < MAX_BOOKINGS; i++) {
        bookings[i].id = i;
        bookings[i].room_number = -1;
        bookings[i].customer_id = -1;
        bookings[i].check_in = -1;
        bookings[i].check_out = -1;
    }

    /* Main loop */
    while (1) {
        printf(">> ");
        fgets(command, 256, stdin);

        if (strcmp(command, "exit\n") == 0) {
            break;
        } else if (strcmp(command, "list\n") == 0) {
            for (i = 0; i < MAX_CUSTOMERS; i++) {
                if (customers[i].name[0] != '\0') {
                    printf("Customer %d: %s\n", customers[i].id, customers[i].name);
                }
            }
            for (i = 0; i < MAX_BOOKINGS; i++) {
                if (bookings[i].room_number != -1 && bookings[i].customer_id != -1) {
                    printf("Booking %d: Room %d for Customer %d\n", bookings[i].id, bookings[i].room_number, bookings[i].customer_id);
                }
            }
        } else if (strcmp(command, "add_customer\n") == 0) {
            printf("Enter customer name: ");
            fgets(customers[MAX_CUSTOMERS - 1].name, 256, stdin);
            printf("Enter customer address: ");
            fgets(customers[MAX_CUSTOMERS - 1].address, 256, stdin);
            printf("Enter customer phone: ");
            fgets(customers[MAX_CUSTOMERS - 1].phone, 256, stdin);
            customers[MAX_CUSTOMERS - 1].id = MAX_CUSTOMERS - 1;
        } else if (strcmp(command, "add_booking\n") == 0) {
            printf("Enter customer ID: ");
            scanf("%d", &customer_id);
            printf("Enter room number: ");
            scanf("%d", &room_number);
            for (i = 0; i < MAX_BOOKINGS; i++) {
                if (bookings[i].room_number == -1 && bookings[i].customer_id == -1) {
                    bookings[i].id = i;
                    bookings[i].room_number = room_number;
                    bookings[i].customer_id = customer_id;
                    bookings[i].check_in = time(NULL);
                    bookings[i].check_out = bookings[i].check_in + 1000;
                    break;
                }
            }
        } else if (strcmp(command, "delete_customer\n") == 0) {
            printf("Enter customer ID: ");
            scanf("%d", &customer_id);
            for (i = 0; i < MAX_CUSTOMERS; i++) {
                if (customers[i].id == customer_id) {
                    for (j = i + 1; j < MAX_CUSTOMERS; j++) {
                        customers[j - 1].id = customers[j].id;
                        strcpy(customers[j - 1].name, customers[j].name);
                        strcpy(customers[j - 1].address, customers[j].address);
                        strcpy(customers[j - 1].phone, customers[j].phone);
                    }
                    customers[MAX_CUSTOMERS - 1].id = -1;
                    customers[MAX_CUSTOMERS - 1].name[0] = '\0';
                    customers[MAX_CUSTOMERS - 1].address[0] = '\0';
                    customers[MAX_CUSTOMERS - 1].phone[0] = '\0';
                    break;
                }
            }
        } else if (strcmp(command, "delete_booking\n") == 0) {
            printf("Enter booking ID: ");
            scanf("%d", &customer_id);
            for (i = 0; i < MAX_BOOKINGS; i++) {
                if (bookings[i].id == customer_id) {
                    for (j = i + 1; j < MAX_BOOKINGS; j++) {
                        bookings[j - 1].id = bookings[j].id;
                        bookings[j - 1].room_number = bookings[j].room_number;
                        bookings[j - 1].customer_id = bookings[j].customer_id;
                        bookings[j - 1].check_in = bookings[j].check_in;
                        bookings[j - 1].check_out = bookings[j].check_out;
                    }
                    bookings[MAX_BOOKINGS - 1].id = -1;
                    bookings[MAX_BOOKINGS - 1].room_number = -1;
                    bookings[MAX_BOOKINGS - 1].customer_id = -1;
                    bookings[MAX_BOOKINGS - 1].check_in = -1;
                    bookings[MAX_BOOKINGS - 1].check_out = -1;
                    break;
                }
            }
        }
    }

    return 0;
}