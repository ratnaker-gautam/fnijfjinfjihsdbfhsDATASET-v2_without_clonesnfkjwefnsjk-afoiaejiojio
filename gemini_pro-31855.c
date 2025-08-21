//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_PLAYERS 4
#define NUM_STOCKS 10
#define MAX_STOCK_PRICE 100

typedef struct {
    char name[20];
    int balance;
    int stocks[NUM_STOCKS];
} player_t;

typedef struct {
    char name[20];
    int price;
} stock_t;

player_t players[NUM_PLAYERS];
stock_t stocks[NUM_STOCKS];
pthread_mutex_t mutex;

void init_players() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].balance = 10000;
        memset(players[i].stocks, 0, sizeof(players[i].stocks));
    }
}

void init_stocks() {
    for (int i = 0; i < NUM_STOCKS; i++) {
        sprintf(stocks[i].name, "Stock %d", i + 1);
        stocks[i].price = rand() % MAX_STOCK_PRICE;
    }
}

void print_players() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].balance);
        for (int j = 0; j < NUM_STOCKS; j++) {
            printf("  %s: %d\n", stocks[j].name, players[i].stocks[j]);
        }
    }
}

void print_stocks() {
    for (int i = 0; i < NUM_STOCKS; i++) {
        printf("%s: %d\n", stocks[i].name, stocks[i].price);
    }
}

void *player_thread(void *arg) {
    int player_id = (int)arg;

    while (1) {
        // Get a random stock
        int stock_id = rand() % NUM_STOCKS;

        // Get a random action (buy or sell)
        int action = rand() % 2;

        // Get a random number of shares
        int shares = rand() % 100;

        // Get the current price of the stock
        int price = stocks[stock_id].price;

        // Perform the action
        if (action == 0) {
            // Buy the stock
            if (players[player_id].balance >= price * shares) {
                players[player_id].balance -= price * shares;
                players[player_id].stocks[stock_id] += shares;
            }
        } else {
            // Sell the stock
            if (players[player_id].stocks[stock_id] >= shares) {
                players[player_id].balance += price * shares;
                players[player_id].stocks[stock_id] -= shares;
            }
        }

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return NULL;
}

void *stock_thread(void *arg) {
    int stock_id = (int)arg;

    while (1) {
        // Update the stock price
        stocks[stock_id].price += (rand() % 10) - 5;

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return NULL;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize the players
    init_players();

    // Initialize the stocks
    init_stocks();

    // Create the player threads
    pthread_t player_threads[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, (void *)i);
    }

    // Create the stock threads
    pthread_t stock_threads[NUM_STOCKS];
    for (int i = 0; i < NUM_STOCKS; i++) {
        pthread_create(&stock_threads[i], NULL, stock_thread, (void *)i);
    }

    // Join the player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Join the stock threads
    for (int i = 0; i < NUM_STOCKS; i++) {
        pthread_join(stock_threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Print the final state of the players
    print_players();

    // Print the final state of the stocks
    print_stocks();

    return 0;
}