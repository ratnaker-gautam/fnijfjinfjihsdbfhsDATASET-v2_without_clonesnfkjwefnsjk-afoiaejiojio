//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the main menu options
#define MENU_OPTION_INCOME 1
#define MENU_OPTION_EXPENSES 2
#define MENU_OPTION_GOALS 3
#define MENU_OPTION_REPORTS 4
#define MENU_OPTION_EXIT 5

// Declare the global variables
double income[12];
double expenses[12][10];
double goals[10];

// Function to print the main menu
void printMainMenu() {
  printf("Personal Finance Planner\n");
  printf("------------------------\n");
  printf("1. Income\n");
  printf("2. Expenses\n");
  printf("3. Goals\n");
  printf("4. Reports\n");
  printf("5. Exit\n");
  printf("------------------------\n");
}

// Function to get the user's input
int getInput() {
  int input;
  printf("Enter your choice: ");
  scanf("%d", &input);
  return input;
}

// Function to process the user's input
void processInput(int input) {
  switch (input) {
    case MENU_OPTION_INCOME:
      enterIncome();
      break;
    case MENU_OPTION_EXPENSES:
      enterExpenses();
      break;
    case MENU_OPTION_GOALS:
      enterGoals();
      break;
    case MENU_OPTION_REPORTS:
      generateReports();
      break;
    case MENU_OPTION_EXIT:
      exit(0);
      break;
    default:
      printf("Invalid input. Please enter a number between 1 and 5.\n");
  }
}

// Function to enter income
void enterIncome() {
  for (int i = 0; i < 12; i++) {
    printf("Enter income for month %d: ", i + 1);
    scanf("%lf", &income[i]);
  }
}

// Function to enter expenses
void enterExpenses() {
  for (int i = 0; i < 12; i++) {
    for (int j = 0; j < 10; j++) {
      printf("Enter expense %d for month %d: ", j + 1, i + 1);
      scanf("%lf", &expenses[i][j]);
    }
  }
}

// Function to enter goals
void enterGoals() {
  for (int i = 0; i < 10; i++) {
    printf("Enter goal %d: ", i + 1);
    scanf("%lf", &goals[i]);
  }
}

// Function to generate reports
void generateReports() {
  // Calculate total income
  double totalIncome = 0;
  for (int i = 0; i < 12; i++) {
    totalIncome += income[i];
  }

  // Calculate total expenses
  double totalExpenses = 0;
  for (int i = 0; i < 12; i++) {
    for (int j = 0; j < 10; j++) {
      totalExpenses += expenses[i][j];
    }
  }

  // Calculate net income
  double netIncome = totalIncome - totalExpenses;

  // Calculate progress towards goals
  double progressTowardsGoals = 0;
  for (int i = 0; i < 10; i++) {
    progressTowardsGoals += goals[i] / netIncome;
  }

  // Print the reports
  printf("Total Income: %.2f\n", totalIncome);
  printf("Total Expenses: %.2f\n", totalExpenses);
  printf("Net Income: %.2f\n", netIncome);
  printf("Progress Towards Goals: %.2f%%\n", progressTowardsGoals * 100);
}

// Main function
int main() {
  // Print the main menu
  printMainMenu();

  // Get the user's input
  int input = getInput();

  // Process the user's input
  processInput(input);

  return 0;
}