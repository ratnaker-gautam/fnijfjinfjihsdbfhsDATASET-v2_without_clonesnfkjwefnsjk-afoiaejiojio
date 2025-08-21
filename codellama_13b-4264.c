//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: calm
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  // Structure to store data of a user
  typedef struct {
    char name[50];
    int age;
    double income;
    double expenses;
    double savings;
  } User;

  // Function to print the user data
  void print_user_data(User user) {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Income: %.2f\n", user.income);
    printf("Expenses: %.2f\n", user.expenses);
    printf("Savings: %.2f\n", user.savings);
  }

  // Function to calculate the user's net worth
  double calculate_net_worth(User user) {
    return user.income - user.expenses - user.savings;
  }

  // Function to calculate the user's savings rate
  double calculate_savings_rate(User user) {
    return user.savings / user.income;
  }

  // Main function
  int main() {
    // Initialize user data
    User user;
    strcpy(user.name, "John Doe");
    user.age = 30;
    user.income = 50000;
    user.expenses = 20000;
    user.savings = 10000;

    // Print user data
    print_user_data(user);

    // Calculate net worth and savings rate
    double net_worth = calculate_net_worth(user);
    double savings_rate = calculate_savings_rate(user);

    // Print net worth and savings rate
    printf("Net Worth: %.2f\n", net_worth);
    printf("Savings Rate: %.2f%%\n", savings_rate * 100);

    return 0;
  }