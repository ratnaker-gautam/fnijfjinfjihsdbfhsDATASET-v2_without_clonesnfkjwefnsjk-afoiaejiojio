//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the company names and their stock prices
char *company_names[] = {"Apple", "Google", "Microsoft", "Amazon", "Tesla"};
double stock_prices[] = {150.00, 125.00, 100.00, 120.00, 115.00};

// Define the main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Create a loop to run the program
  while (1) {
    // Clear the screen
    system("clear");

    // Print a welcome message
    printf("Welcome to the Stock Market Tracker!\n\n");

    // Print the company names and their stock prices
    for (int i = 0; i < 5; i++) {
      printf("%s: $%.2f\n", company_names[i], stock_prices[i]);
    }

    // Get the user's input
    printf("\nWhat would you like to do?\n");
    printf("1. Buy stock\n");
    printf("2. Sell stock\n");
    printf("3. Exit\n");
    int choice;
    scanf("%d", &choice);

    // Handle the user's choice
    switch (choice) {
      case 1:
        // Buy stock
        printf("Which stock would you like to buy?\n");
        for (int i = 0; i < 5; i++) {
          printf("%d. %s\n", i + 1, company_names[i]);
        }
        int company_choice;
        scanf("%d", &company_choice);
        printf("How many shares would you like to buy?\n");
        int num_shares;
        scanf("%d", &num_shares);
        // Calculate the total cost of the purchase
        double total_cost = num_shares * stock_prices[company_choice - 1];
        // Print the total cost
        printf("The total cost of your purchase is $%.2f\n", total_cost);
        // Update the stock price
        stock_prices[company_choice - 1] += (rand() % 10) / 100.0;
        break;
      case 2:
        // Sell stock
        printf("Which stock would you like to sell?\n");
        for (int i = 0; i < 5; i++) {
          printf("%d. %s\n", i + 1, company_names[i]);
        }
        scanf("%d", &company_choice);
        printf("How many shares would you like to sell?\n");
        scanf("%d", &num_shares);
        // Calculate the total proceeds of the sale
        double total_proceeds = num_shares * stock_prices[company_choice - 1];
        // Print the total proceeds
        printf("The total proceeds of your sale are $%.2f\n", total_proceeds);
        // Update the stock price
        stock_prices[company_choice - 1] -= (rand() % 10) / 100.0;
        break;
      case 3:
        // Exit the program
        printf("Thank you for using the Stock Market Tracker!\n");
        return 0;
      default:
        // Print an error message
        printf("Invalid choice\n");
    }
  }

  return 0;
}