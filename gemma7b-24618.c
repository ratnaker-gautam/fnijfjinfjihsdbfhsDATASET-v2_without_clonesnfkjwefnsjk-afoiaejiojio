//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_MEDICATIONS 50

typedef struct Customer {
  char name[50];
  char address[100];
  char phone[20];
  int loyalty_points;
} Customer;

typedef struct Medication {
  char name[50];
  char dosage[20];
  int quantity;
  float price;
} Medication;

Customer customers[MAX_CUSTOMERS];
Medication medications[MAX_MEDICATIONS];

void add_customer(char *name, char *address, char *phone, int loyalty_points) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].name[0] == '\0') {
      strcpy(customers[i].name, name);
      strcpy(customers[i].address, address);
      strcpy(customers[i].phone, phone);
      customers[i].loyalty_points = loyalty_points;
      return;
    }
  }

  printf("Error: Maximum number of customers reached.\n");
}

void add_medication(char *name, char *dosage, int quantity, float price) {
  for (int i = 0; i < MAX_MEDICATIONS; i++) {
    if (medications[i].name[0] == '\0') {
      strcpy(medications[i].name, name);
      strcpy(medications[i].dosage, dosage);
      medications[i].quantity = quantity;
      medications[i].price = price;
      return;
    }
  }

  printf("Error: Maximum number of medications reached.\n");
}

void update_customer_loyalty_points(char *name, int points) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (strcmp(customers[i].name, name) == 0) {
      customers[i].loyalty_points = points;
      return;
    }
  }

  printf("Error: Customer not found.\n");
}

void update_medication_quantity(char *name, int quantity) {
  for (int i = 0; i < MAX_MEDICATIONS; i++) {
    if (strcmp(medications[i].name, name) == 0) {
      medications[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Medication not found.\n");
}

void print_customer_list() {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].name[0] != '\0') {
      printf("Name: %s\n", customers[i].name);
      printf("Address: %s\n", customers[i].address);
      printf("Phone: %s\n", customers[i].phone);
      printf("Loyalty Points: %d\n", customers[i].loyalty_points);
      printf("\n");
    }
  }
}

void print_medication_list() {
  for (int i = 0; i < MAX_MEDICATIONS; i++) {
    if (medications[i].name[0] != '\0') {
      printf("Name: %s\n", medications[i].name);
      printf("Dosage: %s\n", medications[i].dosage);
      printf("Quantity: %d\n", medications[i].quantity);
      printf("Price: %.2f\n", medications[i].price);
      printf("\n");
    }
  }
}

int main() {
  add_customer("John Doe", "123 Main St.", "555-123-456", 100);
  add_customer("Jane Doe", "456 Oak Ave.", "555-234-567", 50);

  add_medication("Acetaminophen", "500mg", 20, 1.25);
  add_medication("Ibuprofen", "200mg", 10, 1.50);

  update_customer_loyalty_points("John Doe", 200);
  update_medication_quantity("Acetaminophen", 15);

  print_customer_list();
  print_medication_list();

  return 0;
}