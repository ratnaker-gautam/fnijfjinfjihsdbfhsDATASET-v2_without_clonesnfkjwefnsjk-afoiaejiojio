//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Define the maximum number of players and stocks
#define MAX_PLAYERS 4
#define MAX_STOCKS 10

// Define the structure of a player
typedef struct {
    char name[20];
    int balance;
    int num_stocks[MAX_STOCKS];
} player_t;

// Define the structure of a stock
typedef struct {
    char name[20];
    float price;
} stock_t;

// Define the global variables
player_t players[MAX_PLAYERS];
stock_t stocks[MAX_STOCKS];
pthread_mutex_t mutex;

// Function to initialize the game
void init_game() {
    // Initialize the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player");
        players[i].balance = 10000;
        for (int j = 0; j < MAX_STOCKS; j++) {
            players[i].num_stocks[j] = 0;
        }
    }

    // Initialize the stocks
    for (int i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].name, "Stock");
        stocks[i].price = (float)rand() / (float)RAND_MAX * 100;
    }

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);
}

// Function to get the stock price
float get_stock_price(char *stock_name) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        if (strcmp(stocks[i].name, stock_name) == 0) {
            return stocks[i].price;
        }
    }

    return -1;
}

// Function to buy a stock
void buy_stock(char *player_name, char *stock_name, int num_shares) {
    // Get the player's index
    int player_index = -1;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (strcmp(players[i].name, player_name) == 0) {
            player_index = i;
            break;
        }
    }

    // Get the stock's index
    int stock_index = -1;
    for (int i = 0; i < MAX_STOCKS; i++) {
        if (strcmp(stocks[i].name, stock_name) == 0) {
            stock_index = i;
            break;
        }
    }

    // Check if the player has enough money
    if (players[player_index].balance < num_shares * stocks[stock_index].price) {
        printf("Not enough money to buy %d shares of %s\n", num_shares, stock_name);
        return;
    }

    // Buy the stock
    pthread_mutex_lock(&mutex);
    players[player_index].balance -= num_shares * stocks[stock_index].price;
    players[player_index].num_stocks[stock_index] += num_shares;
    pthread_mutex_unlock(&mutex);

    printf("%s bought %d shares of %s\n", player_name, num_shares, stock_name);
}

// Function to sell a stock
void sell_stock(char *player_name, char *stock_name, int num_shares) {
    // Get the player's index
    int player_index = -1;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (strcmp(players[i].name, player_name) == 0) {
            player_index = i;
            break;
        }
    }

    // Get the stock's index
    int stock_index = -1;
    for (int i = 0; i < MAX_STOCKS; i++) {
        if (strcmp(stocks[i].name, stock_name) == 0) {
            stock_index = i;
            break;
        }
    }

    // Check if the player has enough shares
    if (players[player_index].num_stocks[stock_index] < num_shares) {
        printf("Not enough shares of %s to sell\n", stock_name);
        return;
    }

    // Sell the stock
    pthread_mutex_lock(&mutex);
    players[player_index].balance += num_shares * stocks[stock_index].price;
    players[player_index].num_stocks[stock_index] -= num_shares;
    pthread_mutex_unlock(&mutex);

    printf("%s sold %d shares of %s\n", player_name, num_shares, stock_name);
}

// Function to print the game state
void print_game_state() {
    // Print the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %s:\n", players[i].name);
        printf("  Balance: %d\n", players[i].balance);
        printf("  Stocks:\n");
        for (int j = 0; j < MAX_STOCKS; j++) {
            if (players[i].num_stocks[j] > 0) {
                printf("    %s: %d shares\n", stocks[j].name, players[i].num_stocks[j]);
            }
        }
    }

    // Print the stocks
    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("Stock %s:\n", stocks[i].name);
        printf("  Price: %.2f\n", stocks[i].price);
    }
}

// Function to main
int main() {
    // Initialize the game
    init_game();

    // Print the game state
    print_game_state();

    // Run the game loop
    while (1) {
        // Get the player's input
        char player_name[20];
        char command[20];
        char stock_name[20];
        int num_shares;

        printf("Enter your name: ");
        scanf("%s", player_name);

        printf("Enter a command (buy, sell, or print): ");
        scanf("%s", command);

        if (strcmp(command, "buy") == 0) {
            printf("Enter the stock name: ");
            scanf("%s", stock_name);

            printf("Enter the number of shares: ");
            scanf("%d", &num_shares);

            buy_stock(player_name, stock_name, num_shares);
        } else if (strcmp(command, "sell") == 0) {
            printf("Enter the stock name: ");
            scanf("%s", stock_name);

            printf("Enter the number of shares: ");
            scanf("%d", &num_shares);

            sell_stock(player_name, stock_name, num_shares);
        } else if (strcmp(command, "print") == 0) {
            print_game_state();
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}