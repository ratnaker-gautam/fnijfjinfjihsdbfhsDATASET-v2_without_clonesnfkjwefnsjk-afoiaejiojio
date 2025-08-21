//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

struct Room {
  int room_no;
  char status;
  int occupancy;
  struct Room *next;
};

struct Reception {
  char name[50];
  int contact_no;
  struct Room *room_booked;
  struct Reception *next;
};

void insert_room(struct Room **head) {
  struct Room *new_room = (struct Room *)malloc(sizeof(struct Room));
  printf("Enter room number: ");
  scanf("%d", &new_room->room_no);
  printf("Enter room status (available/occupied): ");
  scanf(" %c", &new_room->status);
  printf("Enter occupancy: ");
  scanf("%d", &new_room->occupancy);
  new_room->next = *head;
  *head = new_room;
}

void insert_reception(struct Reception **head) {
  struct Reception *new_reception = (struct Reception *)malloc(sizeof(struct Reception));
  printf("Enter name: ");
  scanf("%s", new_reception->name);
  printf("Enter contact number: ");
  scanf("%d", &new_reception->contact_no);
  new_reception->room_booked = NULL;
  new_reception->next = *head;
  *head = new_reception;
}

void check_room_status(struct Room *room) {
  if (room->status == 'A') {
    printf("Room No: %d, Status: Available, Occupancy: %d\n", room->room_no, room->occupancy);
  } else if (room->status == 'O') {
    printf("Room No: %d, Status: Occupied, Occupancy: %d\n", room->room_no, room->occupancy);
  } else {
    printf("Error: Invalid room status.\n");
  }
}

void book_room(struct Reception *reception) {
  struct Room *room = NULL;
  printf("Enter room number: ");
  int room_no = 0;
  scanf("%d", &room_no);
  room = search_room(room_no, reception->room_booked);
  if (room) {
    if (room->status == 'A') {
      room->occupancy = reception->contact_no;
      room->status = 'O';
      printf("Room booked successfully.\n");
    } else {
      printf("Error: Room is not available.\n");
    }
  } else {
    printf("Error: Room not found.\n");
  }
}

void search_room(int room_no, struct Room *room) {
  while (room) {
    if (room->room_no == room_no) {
      return room;
    }
    room = room->next;
  }
  return NULL;
}

int main() {
  struct Room *head_room = NULL;
  struct Reception *head_reception = NULL;

  insert_room(&head_room);
  insert_reception(&head_reception);
  book_room(head_reception);
  check_room_status(head_room);

  return 0;
}