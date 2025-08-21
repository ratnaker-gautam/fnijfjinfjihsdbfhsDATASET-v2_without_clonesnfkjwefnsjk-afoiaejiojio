//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void main() {
  int choice, i, total = 0, expense_id = 1;
  char name[20];

  printf("Welcome to the Expense Tracker!\n");
  printf("Please select an option:\n");
  printf("1. Add Expense\n");
  printf("2. View Expenses\n");
  printf("3. Search Expenses\n");
  printf("4. Exit\n");

  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter the expense name: ");
      scanf("%s", name);

      printf("Enter the expense amount: ");
      scanf("%d", &i);

      total += i;
      expense_id++;

      FILE *fp = fopen("expenses.txt", "a");
      fprintf(fp, "%d, %s, %d\n", expense_id, name, i);
      fclose(fp);

      printf("Expense added successfully!\n");
      break;

    case 2:
      fp = fopen("expenses.txt", "r");
      printf("List of expenses:\n");
      while (fscanf(fp, "%d, %s, %d\n", &i, name, &i) != EOF) {
        printf("%d. %s: %d\n", expense_id, name, i);
      }
      fclose(fp);
      break;

    case 3:
      printf("Enter the expense name: ");
      scanf("%s", name);

      fp = fopen("expenses.txt", "r");
      printf("List of expenses matching '%s':\n", name);
      while (fscanf(fp, "%d, %s, %d\n", &i, name, &i) != EOF) {
        if (strcmp(name, name) == 0) {
          printf("%d. %s: %d\n", expense_id, name, i);
        }
      }
      fclose(fp);
      break;

    case 4:
      printf("Thank you for using the Expense Tracker!\n");
      break;
  }

  return 0;
}