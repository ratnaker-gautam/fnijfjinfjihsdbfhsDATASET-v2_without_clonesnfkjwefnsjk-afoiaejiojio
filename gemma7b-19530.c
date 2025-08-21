//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

struct room {
  int number;
  char status;
  struct guest *guest_info;
};

struct guest {
  char name[50];
  int room_number;
  struct reservation *reservation_info;
};

struct reservation {
  char date[50];
  int number_of_guests;
  struct payment *payment_info;
};

struct payment {
  char payment_method[50];
  int amount;
  struct invoice *invoice_info;
};

struct invoice {
  char invoice_id[50];
  char invoice_date[50];
  int total_amount;
  struct guest *guest_info;
};

int main() {
  // Create a list of rooms
  struct room rooms[10] = {
    {1, 'O', NULL},
    {2, 'A', NULL},
    {3, 'O', NULL},
    {4, 'A', NULL},
    {5, 'O', NULL},
    {6, 'A', NULL},
    {7, 'O', NULL},
    {8, 'A', NULL},
    {9, 'O', NULL},
    {10, 'A', NULL}
  };

  // Create a list of guests
  struct guest guests[5] = {
    {"John Doe", 1, NULL},
    {"Jane Doe", 2, NULL},
    {"Bill Smith", 3, NULL},
    {"Mary Jones", 4, NULL},
    {"Bob Brown", 5, NULL}
  };

  // Create a list of reservations
  struct reservation reservations[10] = {
    {"2023-01-01", 2, NULL},
    {"2023-01-02", 4, NULL},
    {"2023-01-03", 1, NULL},
    {"2023-01-04", 3, NULL},
    {"2023-01-05", 5, NULL},
    {"2023-01-06", 2, NULL},
    {"2023-01-07", 4, NULL},
    {"2023-01-08", 1, NULL},
    {"2023-01-09", 3, NULL},
    {"2023-01-10", 5, NULL}
  };

  // Create a list of payments
  struct payment payments[5] = {
    {"Credit Card", 100, NULL},
    {"Cash", 50, NULL},
    {"Debit Card", 75, NULL},
    {"Paypal", 25, NULL},
    {"Bitcoin", 20, NULL}
  };

  // Create a list of invoices
  struct invoice invoices[3] = {
    {"1234", "2023-01-01", 250, &guests[0], NULL},
    {"5678", "2023-01-02", 125, &guests[1], NULL},
    {"9012", "2023-01-03", 50, &guests[2], NULL}
  };

  // Print the room status
  for (int i = 0; i < 10; i++) {
    printf("Room %d: %c\n", rooms[i].number, rooms[i].status);
  }

  // Print the guest information
  for (int i = 0; i < 5; i++) {
    printf("Guest %d: %s, Room %d\n", guests[i].room_number, guests[i].name);
  }

  // Print the reservation information
  for (int i = 0; i < 10; i++) {
    printf("Reservation %d: %s, Number of Guests %d\n", reservations[i].number_of_guests, reservations[i].date);
  }

  // Print the payment information
  for (int i = 0; i < 5; i++) {
    printf("Payment %d: %s, Amount %d\n", payments[i].amount, payments[i].payment_method);
  }

  // Print the invoice information
  for (int i = 0; i < 3; i++) {
    printf("Invoice %d: %s, Total Amount %d\n", invoices[i].total_amount, invoices[i].invoice_id);
  }

  return 0;
}