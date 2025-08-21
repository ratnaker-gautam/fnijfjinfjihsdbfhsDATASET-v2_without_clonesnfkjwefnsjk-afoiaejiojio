//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct Medicine {
  char name[50];
  char manufacturer[50];
  int quantity;
  float price;
} Medicine;

// Function to add a new medicine to the store
void addMedicine(Medicine *medicines, int *numMedicines) {
  printf("Enter the name of the medicine: ");
  scanf("%s", medicines[*numMedicines].name);
  printf("Enter the manufacturer of the medicine: ");
  scanf("%s", medicines[*numMedicines].manufacturer);
  printf("Enter the quantity of the medicine: ");
  scanf("%d", &medicines[*numMedicines].quantity);
  printf("Enter the price of the medicine: ");
  scanf("%f", &medicines[*numMedicines].price);
  (*numMedicines)++;
}

// Function to display all the medicines in the store
void displayMedicines(Medicine *medicines, int numMedicines) {
  printf("Here is a list of all the medicines in the store:\n");
  for (int i = 0; i < numMedicines; i++) {
    printf("%s, %s, %d, %f\n", medicines[i].name, medicines[i].manufacturer, medicines[i].quantity, medicines[i].price);
  }
}

// Function to search for a medicine by name
int searchMedicine(Medicine *medicines, int numMedicines, char *name) {
  for (int i = 0; i < numMedicines; i++) {
    if (strcmp(medicines[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// Function to sell a medicine
void sellMedicine(Medicine *medicines, int *numMedicines) {
  char name[50];
  int quantity;
  printf("Enter the name of the medicine you want to sell: ");
  scanf("%s", name);
  int index = searchMedicine(medicines, *numMedicines, name);
  if (index == -1) {
    printf("Medicine not found!\n");
    return;
  }
  printf("Enter the quantity of the medicine you want to sell: ");
  scanf("%d", &quantity);
  if (medicines[index].quantity < quantity) {
    printf("Not enough stock!\n");
    return;
  }
  medicines[index].quantity -= quantity;
  printf("Medicine sold successfully!\n");
}

// Function to generate a bill
void generateBill(Medicine *medicines, int numMedicines) {
  float total = 0;
  printf("Here is your bill:\n");
  for (int i = 0; i < numMedicines; i++) {
    printf("%s, %s, %d, %f\n", medicines[i].name, medicines[i].manufacturer, medicines[i].quantity, medicines[i].price);
    total += medicines[i].quantity * medicines[i].price;
  }
  printf("Total: %f\n", total);
}

// Main function
int main() {
  Medicine medicines[100];
  int numMedicines = 0;
  int choice;
  do {
    printf("1. Add a new medicine\n");
    printf("2. Display all medicines\n");
    printf("3. Search for a medicine\n");
    printf("4. Sell a medicine\n");
    printf("5. Generate a bill\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice) {
      case 1:
        addMedicine(medicines, &numMedicines);
        break;
      case 2:
        displayMedicines(medicines, numMedicines);
        break;
      case 3:
        char name[50];
        printf("Enter the name of the medicine you want to search for: ");
        scanf("%s", name);
        int index = searchMedicine(medicines, numMedicines, name);
        if (index == -1) {
          printf("Medicine not found!\n");
        } else {
          printf("Medicine found!\n");
        }
        break;
      case 4:
        sellMedicine(medicines, &numMedicines);
        break;
      case 5:
        generateBill(medicines, numMedicines);
        break;
      case 6:
        printf("Exiting the program!\n");
        break;
      default:
        printf("Invalid choice!\n");
    }
  } while (choice != 6);
  return 0;
}