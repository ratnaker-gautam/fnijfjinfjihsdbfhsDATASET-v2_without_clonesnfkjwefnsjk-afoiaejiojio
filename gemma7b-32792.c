//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void main()
{
  system("CLS");
  printf("-----------------------------------------------------\n");
  printf("C Personal Finance Planner - 1980s Edition\n");
  printf("-----------------------------------------------------\n");

  // Define variables
  int income = 0;
  int expenses = 0;
  int savings = 0;
  char name[20];

  // Get user name
  printf("What is your name? ");
  scanf("%s", name);

  // Get user income
  printf("What is your monthly income? ");
  scanf("%d", &income);

  // Get user expenses
  printf("What are your monthly expenses? ");
  scanf("%d", &expenses);

  // Calculate savings
  savings = income - expenses;

  // Display results
  printf("Hello, %s! Here is your personal finance summary:\n", name);
  printf("-----------------------------------------------------\n");
  printf("Income: $%d\n", income);
  printf("Expenses: $%d\n", expenses);
  printf("Savings: $%d\n", savings);
  printf("-----------------------------------------------------\n");

  // Encourage savings
  if (savings > 0)
  {
    printf("Congratulations, %s! You are saving wisely!\n", name);
  }
  else
  {
    printf("Warning, %s, you need to cut back on expenses or increase your income!\n", name);
  }

  // Thank you
  printf("Thank you for using the C Personal Finance Planner, %s! See you next month!\n", name);

  return 0;
}