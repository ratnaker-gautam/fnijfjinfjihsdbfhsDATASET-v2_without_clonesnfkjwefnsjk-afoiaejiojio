//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

typedef struct Medicine {
  char name[20];
  int quantity;
  float price;
} Medicine;

struct Medicine medicines[100];

void display_medicines() {
  for (int i = 0; i < 100; i++) {
    if (medicines[i].quantity > 0) {
      printf("%s - %d - %.2f\n", medicines[i].name, medicines[i].quantity, medicines[i].price);
    }
  }
}

void add_medicine(char *name, int quantity, float price) {
  for (int i = 0; i < 100; i++) {
    if (medicines[i].quantity == 0) {
      strcpy(medicines[i].name, name);
      medicines[i].quantity = quantity;
      medicines[i].price = price;
      return;
    }
  }

  printf("Error: No space for new medicine.\n");
}

void remove_medicine(char *name) {
  for (int i = 0; i < 100; i++) {
    if (strcmp(medicines[i].name, name) == 0) {
      medicines[i].quantity = 0;
      printf("Medicine removed: %s\n", name);
      return;
    }
  }

  printf("Error: Medicine not found.\n");
}

int main() {
  add_medicine("Paracetamol", 100, 2.5);
  add_medicine("Ibuprofen", 50, 3.2);
  add_medicine("Acetaminophen", 20, 2.2);
  display_medicines();

  remove_medicine("Ibuprofen");
  display_medicines();

  return 0;
}