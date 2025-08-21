//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int room_number;
  char *room_type;
  float price;
  int availability;
} room;

typedef struct {
  char *first_name;
  char *last_name;
  char *email;
  char *phone_number;
  int room_number;
  int check_in_date;
  int check_out_date;
} guest;

room rooms[] = {
  {101, "Standard", 100.0, 1},
  {102, "Deluxe", 150.0, 1},
  {103, "Suite", 200.0, 1},
  {104, "Presidential", 300.0, 1}
};

guest guests[] = {
  {"John", "Doe", "john.doe@example.com", "+1234567890", 101, 20230301, 20230305},
  {"Jane", "Doe", "jane.doe@example.com", "+1234567891", 102, 20230302, 20230306}
};

int main() {
  int choice;

  while (1) {
    printf("1. Check availability\n");
    printf("2. Book a room\n");
    printf("3. Check out\n");
    printf("4. Exit\n");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        check_availability();
        break;
      case 2:
        book_room();
        break;
      case 3:
        check_out();
        break;
      case 4:
        exit(0);
      default:
        printf("Invalid choice\n");
    }
  }

  return 0;
}

void check_availability() {
  int room_number;

  printf("Enter room number: ");
  scanf("%d", &room_number);

  for (int i = 0; i < sizeof(rooms) / sizeof(room); i++) {
    if (rooms[i].room_number == room_number) {
      if (rooms[i].availability) {
        printf("Room %d is available\n", room_number);
      } else {
        printf("Room %d is not available\n", room_number);
      }

      return;
    }
  }

  printf("Room %d not found\n", room_number);
}

void book_room() {
  int room_number;

  printf("Enter room number: ");
  scanf("%d", &room_number);

  for (int i = 0; i < sizeof(rooms) / sizeof(room); i++) {
    if (rooms[i].room_number == room_number) {
      if (rooms[i].availability) {
        char first_name[20];
        char last_name[20];
        char email[50];
        char phone_number[20];
        int check_in_date;
        int check_out_date;

        printf("Enter first name: ");
        scanf("%s", first_name);

        printf("Enter last name: ");
        scanf("%s", last_name);

        printf("Enter email: ");
        scanf("%s", email);

        printf("Enter phone number: ");
        scanf("%s", phone_number);

        printf("Enter check-in date (YYYYMMDD): ");
        scanf("%d", &check_in_date);

        printf("Enter check-out date (YYYYMMDD): ");
        scanf("%d", &check_out_date);

        rooms[i].availability = 0;

        guest new_guest = {first_name, last_name, email, phone_number, room_number, check_in_date, check_out_date};

        guests[sizeof(guests) / sizeof(guest)] = new_guest;

        printf("Room %d booked successfully\n", room_number);
      } else {
        printf("Room %d is not available\n", room_number);
      }

      return;
    }
  }

  printf("Room %d not found\n", room_number);
}

void check_out() {
  int room_number;

  printf("Enter room number: ");
  scanf("%d", &room_number);

  for (int i = 0; i < sizeof(guests) / sizeof(guest); i++) {
    if (guests[i].room_number == room_number) {
      int days_stayed = (guests[i].check_out_date - guests[i].check_in_date) / 100;

      float total_price = rooms[room_number - 1].price * days_stayed;

      printf("Total price: %.2f\n", total_price);

      for (int j = i; j < sizeof(guests) / sizeof(guest) - 1; j++) {
        guests[j] = guests[j + 1];
      }

      rooms[room_number - 1].availability = 1;

      printf("Checked out successfully\n");

      return;
    }
  }

  printf("Guest not found\n");
}