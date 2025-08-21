//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[50];
  int quantity;
  float price;
} medicine;

int main() {
  medicine *ms;
  int n, i;
  char ch;

  printf("Enter the number of medicines: ");
  scanf("%d", &n);

  ms = (medicine *)malloc(n * sizeof(medicine));

  for (i = 0; i < n; i++) {
    printf("Enter the name of the medicine %d: ", i + 1);
    scanf("%s", ms[i].name);
    printf("Enter the quantity of the medicine %d: ", i + 1);
    scanf("%d", &ms[i].quantity);
    printf("Enter the price of the medicine %d: ", i + 1);
    scanf("%f", &ms[i].price);
  }

  do {
    printf("\n1. Display the list of medicines\n");
    printf("2. Search for a medicine\n");
    printf("3. Add a new medicine\n");
    printf("4. Delete a medicine\n");
    printf("5. Update the quantity of a medicine\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf(" %c", &ch);

    switch (ch) {
      case '1':
        printf("\nList of medicines:\n");
        for (i = 0; i < n; i++) {
          printf("%s\t%d\t%f\n", ms[i].name, ms[i].quantity, ms[i].price);
        }
        break;
      case '2':
        char name[50];
        printf("\nEnter the name of the medicine to search for: ");
        scanf("%s", name);
        for (i = 0; i < n; i++) {
          if (strcmp(ms[i].name, name) == 0) {
            printf("\nMedicine found:\n");
            printf("Name: %s\n", ms[i].name);
            printf("Quantity: %d\n", ms[i].quantity);
            printf("Price: %f\n", ms[i].price);
            break;
          }
        }
        if (i == n) {
          printf("\nMedicine not found.\n");
        }
        break;
      case '3':
        medicine newMedicine;
        printf("\nEnter the name of the new medicine: ");
        scanf("%s", newMedicine.name);
        printf("Enter the quantity of the new medicine: ");
        scanf("%d", &newMedicine.quantity);
        printf("Enter the price of the new medicine: ");
        scanf("%f", &newMedicine.price);
        ms = (medicine *)realloc(ms, (n + 1) * sizeof(medicine));
        ms[n++] = newMedicine;
        printf("\nNew medicine added.\n");
        break;
      case '4':
        char delName[50];
        printf("\nEnter the name of the medicine to delete: ");
        scanf("%s", delName);
        for (i = 0; i < n; i++) {
          if (strcmp(ms[i].name, delName) == 0) {
            for (int j = i; j < n - 1; j++) {
              ms[j] = ms[j + 1];
            }
            n--;
            printf("\nMedicine deleted.\n");
            break;
          }
        }
        if (i == n) {
          printf("\nMedicine not found.\n");
        }
        break;
      case '5':
        char updateName[50];
        int newQuantity;
        printf("\nEnter the name of the medicine to update: ");
        scanf("%s", updateName);
        for (i = 0; i < n; i++) {
          if (strcmp(ms[i].name, updateName) == 0) {
            printf("Enter the new quantity for the medicine: ");
            scanf("%d", &newQuantity);
            ms[i].quantity = newQuantity;
            printf("\nMedicine quantity updated.\n");
            break;
          }
        }
        if (i == n) {
          printf("\nMedicine not found.\n");
        }
        break;
      case '6':
        printf("\nExiting the program.\n");
        break;
      default:
        printf("\nInvalid choice.\n");
        break;
    }
  } while (ch != '6');

  free(ms);
  return 0;
}