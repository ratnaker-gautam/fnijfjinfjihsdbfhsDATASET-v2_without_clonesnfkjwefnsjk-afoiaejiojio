//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the road as a 2D array of characters
char road[20][20];

// Define the cars as a linked list of structs
struct car {
  int x;
  int y;
  int speed;
  struct car *next;
};

// Create a new car
struct car *create_car(int x, int y, int speed) {
  struct car *new_car = malloc(sizeof(struct car));
  new_car->x = x;
  new_car->y = y;
  new_car->speed = speed;
  new_car->next = NULL;
  return new_car;
}

// Add a car to the linked list
void add_car(struct car **head, struct car *new_car) {
  if (*head == NULL) {
    *head = new_car;
  } else {
    struct car *current = *head;
    while (current->next != NULL) {
      current = current->next;
    }
    current->next = new_car;
  }
}

// Move the cars
void move_cars(struct car **head) {
  struct car *current = *head;
  while (current != NULL) {
    current->x += current->speed;
    if (current->x >= 20) {
      current->x = 0;
    }
    current = current->next;
  }
}

// Draw the road
void draw_road(struct car **head) {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      road[i][j] = ' ';
    }
  }

  struct car *current = *head;
  while (current != NULL) {
    road[current->y][current->x] = 'C';
    current = current->next;
  }

  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      printf("%c", road[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the road
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      road[i][j] = ' ';
    }
  }

  // Create a linked list of cars
  struct car *head = NULL;
  add_car(&head, create_car(0, 0, 1));
  add_car(&head, create_car(5, 5, 2));
  add_car(&head, create_car(10, 10, 3));

  // Simulate the traffic flow
  for (int i = 0; i < 100; i++) {
    move_cars(&head);
    draw_road(&head);
  }

  return 0;
}