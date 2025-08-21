//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: relaxed
// Welcome to the Stock Market Mania!

#include <stdio.h>
#include <stdlib.h>

// Let's define the players
struct Stock {
    char *name;
    double price;
    double last_price;
    double change;
};

// Now, let's play the game!
int main() {
    // Declare our stock exchange
    struct Stock exchange[] = {
        { "Apple", 150.12, 149.87, 0.25 },
        { "Microsoft", 230.45, 229.32, 1.13 },
        { "Amazon", 285.67, 284.23, 1.44 },
        { "Tesla", 900.10, 895.05, 5.05 },
        { "Nvidia", 250.23, 248.56, 1.67 }
    };

    // Let's get the market update
    printf("Welcome to the Stock Market Mania!\n");
    for (int i = 0; i < 5; i++) {
        printf("%-10s: $%.2f (%.2f%%)\n", exchange[i].name, exchange[i].price, exchange[i].change);
    }

    // Now, let's allow the player to trade
    char choice;
    while (1) {
        printf("\nWhat would you like to do next?\n");
        printf("[B]uy, [S]ell, or [Q]uit: ");
        scanf(" %c", &choice);

        // Check the player's choice
        switch (choice) {
            case 'B':
                // Buy stocks
                printf("Which stock would you like to buy? ");
                char stock_name[10];
                scanf("%s", stock_name);

                // Find the stock in our exchange
                int found = 0;
                for (int i = 0; i < 5; i++) {
                    if (strcmp(exchange[i].name, stock_name) == 0) {
                        // Stock found!
                        found = 1;
                        printf("How many shares would you like to buy? ");
                        int shares;
                        scanf("%d", &shares);

                        // Calculate the total cost
                        double total_cost = shares * exchange[i].price;
                        printf("Total cost: $%.2f\n", total_cost);

                        // Update the player's balance
                        // ... (for simplicity, we'll assume the player has enough money)

                        // Update the stock's price
                        exchange[i].price += 0.05 * exchange[i].price; // Random price increase

                        break;
                    }
                }

                // Stock not found
                if (!found) {
                    printf("Sorry, that stock is not available.\n");
                }

                break;

            case 'S':
                // Sell stocks
                printf("Which stock would you like to sell? ");
                char sell_stock_name[10];
                scanf("%s", sell_stock_name);

                // Find the stock in our exchange
                found = 0;
                for (int i = 0; i < 5; i++) {
                    if (strcmp(exchange[i].name, sell_stock_name) == 0) {
                        // Stock found!
                        found = 1;
                        printf("How many shares would you like to sell? ");
                        int sell_shares;
                        scanf("%d", &sell_shares);

                        // Calculate the total value
                        double total_value = sell_shares * exchange[i].price;
                        printf("Total value: $%.2f\n", total_value);

                        // Update the player's balance
                        // ... (for simplicity, we'll assume the player has enough stocks)

                        // Update the stock's price
                        exchange[i].price -= 0.05 * exchange[i].price; // Random price decrease

                        break;
                    }
                }

                // Stock not found
                if (!found) {
                    printf("Sorry, that stock is not available.\n");
                }

                break;

            case 'Q':
                // Quit the game
                printf("Thanks for playing!\n");
                return 0;

            default:
                // Invalid choice
                printf("Invalid choice. Please enter [B], [S], or [Q].\n");
        }
    }

    return 0;
}