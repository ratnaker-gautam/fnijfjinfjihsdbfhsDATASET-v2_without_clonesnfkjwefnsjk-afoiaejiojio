//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_ACCOUNTS 10
#define NUM_PLAYERS 4
#define MAX_TRANSACTIONS 1000

// Account structure
struct account {
    int balance;
    pthread_mutex_t lock;
};

// Player structure
struct player {
    int id;
    int num_transactions;
    struct transaction *transactions;
};

// Transaction structure
struct transaction {
    int amount;
    int from_account;
    int to_account;
};

// Shared data
struct shared_data {
    struct account accounts[NUM_ACCOUNTS];
    struct player players[NUM_PLAYERS];
    int num_transactions;
};

// Mutex for shared data
pthread_mutex_t shared_data_lock;

// Initialize the shared data
void init_shared_data(struct shared_data *shared_data) {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        shared_data->accounts[i].balance = 1000;
        pthread_mutex_init(&shared_data->accounts[i].lock, NULL);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        shared_data->players[i].id = i;
        shared_data->players[i].num_transactions = 0;
        shared_data->players[i].transactions = malloc(sizeof(struct transaction) * MAX_TRANSACTIONS);
    }

    shared_data->num_transactions = 0;
}

// Free the shared data
void free_shared_data(struct shared_data *shared_data) {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        pthread_mutex_destroy(&shared_data->accounts[i].lock);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        free(shared_data->players[i].transactions);
    }
}

// Transfer money from one account to another
void transfer_money(struct shared_data *shared_data, int from_account, int to_account, int amount) {
    // Lock the accounts
    pthread_mutex_lock(&shared_data->accounts[from_account].lock);
    pthread_mutex_lock(&shared_data->accounts[to_account].lock);

    // Check if the from account has enough money
    if (shared_data->accounts[from_account].balance >= amount) {
        // Transfer the money
        shared_data->accounts[from_account].balance -= amount;
        shared_data->accounts[to_account].balance += amount;

        // Update the transaction log
        int transaction_id = shared_data->num_transactions++;
        shared_data->players[pthread_self() - 1].transactions[shared_data->players[pthread_self() - 1].num_transactions++] = (struct transaction) {
            .amount = amount,
            .from_account = from_account,
            .to_account = to_account
        };

        printf("Transaction %d: %d from account %d to account %d\n", transaction_id, amount, from_account, to_account);
    }

    // Unlock the accounts
    pthread_mutex_unlock(&shared_data->accounts[to_account].lock);
    pthread_mutex_unlock(&shared_data->accounts[from_account].lock);
}

// Player thread
void *player_thread(void *arg) {
    struct shared_data *shared_data = (struct shared_data *)arg;

    // Generate random transactions
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        int from_account = rand() % NUM_ACCOUNTS;
        int to_account = rand() % NUM_ACCOUNTS;
        int amount = rand() % 1000;

        // Transfer the money
        transfer_money(shared_data, from_account, to_account, amount);
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the shared data
    struct shared_data shared_data;
    init_shared_data(&shared_data);

    // Create the player threads
    pthread_t player_threads[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, &shared_data);
    }

    // Join the player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Free the shared data
    free_shared_data(&shared_data);

    return 0;
}