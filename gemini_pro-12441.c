//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  char *name;
  char *room_number;
  uint32_t checked_in;
} guest_t;

typedef struct {
  guest_t *guests;
  size_t num_guests;
  size_t capacity;
} hotel_t;

hotel_t *hotel_create(size_t capacity) {
  hotel_t *hotel = malloc(sizeof(hotel_t));
  if (!hotel) {
    return NULL;
  }

  hotel->guests = malloc(sizeof(guest_t) * capacity);
  if (!hotel->guests) {
    free(hotel);
    return NULL;
  }

  hotel->num_guests = 0;
  hotel->capacity = capacity;

  return hotel;
}

void hotel_destroy(hotel_t *hotel) {
  if (!hotel) {
    return;
  }

  for (size_t i = 0; i < hotel->num_guests; i++) {
    free(hotel->guests[i].name);
    free(hotel->guests[i].room_number);
  }

  free(hotel->guests);
  free(hotel);
}

int hotel_add_guest(hotel_t *hotel, const char *name, const char *room_number) {
  if (!hotel || !name || !room_number) {
    return -1;
  }

  if (hotel->num_guests == hotel->capacity) {
    return -1;
  }

  guest_t guest;
  guest.name = strdup(name);
  if (!guest.name) {
    return -1;
  }

  guest.room_number = strdup(room_number);
  if (!guest.room_number) {
    free(guest.name);
    return -1;
  }

  guest.checked_in = 0;

  hotel->guests[hotel->num_guests++] = guest;

  return 0;
}

int hotel_check_in_guest(hotel_t *hotel, const char *name) {
  if (!hotel || !name) {
    return -1;
  }

  for (size_t i = 0; i < hotel->num_guests; i++) {
    if (strcmp(hotel->guests[i].name, name) == 0) {
      hotel->guests[i].checked_in = 1;
      return 0;
    }
  }

  return -1;
}

int hotel_check_out_guest(hotel_t *hotel, const char *name) {
  if (!hotel || !name) {
    return -1;
  }

  for (size_t i = 0; i < hotel->num_guests; i++) {
    if (strcmp(hotel->guests[i].name, name) == 0) {
      hotel->guests[i].checked_in = 0;
      return 0;
    }
  }

  return -1;
}

int hotel_remove_guest(hotel_t *hotel, const char *name) {
  if (!hotel || !name) {
    return -1;
  }

  for (size_t i = 0; i < hotel->num_guests; i++) {
    if (strcmp(hotel->guests[i].name, name) == 0) {
      for (size_t j = i + 1; j < hotel->num_guests; j++) {
        hotel->guests[j - 1] = hotel->guests[j];
      }

      free(hotel->guests[hotel->num_guests - 1].name);
      free(hotel->guests[hotel->num_guests - 1].room_number);

      hotel->num_guests--;

      return 0;
    }
  }

  return -1;
}

int main() {
  hotel_t *hotel = hotel_create(100);

  hotel_add_guest(hotel, "John Smith", "101");
  hotel_add_guest(hotel, "Jane Doe", "102");
  hotel_add_guest(hotel, "Bill Jones", "103");

  hotel_check_in_guest(hotel, "John Smith");
  hotel_check_in_guest(hotel, "Jane Doe");

  hotel_remove_guest(hotel, "Bill Jones");

  hotel_destroy(hotel);

  return 0;
}