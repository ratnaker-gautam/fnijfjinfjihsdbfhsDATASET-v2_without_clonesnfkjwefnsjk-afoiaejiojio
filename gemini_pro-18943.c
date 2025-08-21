//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store income and expense items
typedef struct {
  char description[50];
  float amount;
} Item;

// Function to add an income item to the list
void addIncome(Item *list, int *count, char *desc, float amt) {
  if (*count < 10) {
    strcpy(list[*count].description, desc);
    list[*count].amount = amt;
    (*count)++;
  } else {
    printf("Income list is full! Cannot add more items.\n");
  }
}

// Function to add an expense item to the list
void addExpense(Item *list, int *count, char *desc, float amt) {
  if (*count < 10) {
    strcpy(list[*count].description, desc);
    list[*count].amount = -amt; // Negative sign to distinguish expenses from incomes
    (*count)++;
  } else {
    printf("Expense list is full! Cannot add more items.\n");
  }
}

// Function to print the list of income and expense items
void printList(Item *list, int count) {
  printf("Income:\n");
  for (int i = 0; i < count; i++) {
    if (list[i].amount > 0) {
      printf(" - %s: %.2f\n", list[i].description, list[i].amount);
    }
  }
  printf("Expenses:\n");
  for (int i = 0; i < count; i++) {
    if (list[i].amount < 0) {
      printf(" - %s: %.2f\n", list[i].description, -list[i].amount);
    }
  }
}

// Function to calculate the total income
float getTotalIncome(Item *list, int count) {
  float total = 0;
  for (int i = 0; i < count; i++) {
    if (list[i].amount > 0) {
      total += list[i].amount;
    }
  }
  return total;
}

// Function to calculate the total expenses
float getTotalExpenses(Item *list, int count) {
  float total = 0;
  for (int i = 0; i < count; i++) {
    if (list[i].amount < 0) {
      total += -list[i].amount;
    }
  }
  return total;
}

int main() {
  // Initialize the list of income and expense items
  Item list[10];
  int count = 0;

  // Add some sample income and expense items
  addIncome(list, &count, "Salary", 2000);
  addIncome(list, &count, "Investment income", 100);
  addExpense(list, &count, "Rent", 800);
  addExpense(list, &count, "Groceries", 200);
  addExpense(list, &count, "Entertainment", 100);

  // Print the list of income and expense items
  printList(list, count);

  // Calculate and print the total income and expenses
  float totalIncome = getTotalIncome(list, count);
  float totalExpenses = getTotalExpenses(list, count);
  printf("Total income: %.2f\n", totalIncome);
  printf("Total expenses: %.2f\n", totalExpenses);

  // Calculate and print the net income (income - expenses)
  float netIncome = totalIncome - totalExpenses;
  printf("Net income: %.2f\n", netIncome);

  return 0;
}