//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TRANSACTIONS 100
#define MAX_THREADS 10

typedef struct {
    int id;
    char description[50];
    float amount;
    time_t timestamp;
} Transaction;

Transaction transactions[MAX_TRANSACTIONS];
int num_transactions = 0;

pthread_mutex_t transaction_mutex = PTHREAD_MUTEX_INITIALIZER;

void* add_transaction(void* arg) {
    int id = *(int*) arg;
    char description[50];
    float amount;
    time_t timestamp;

    printf("Enter transaction details for thread %d:\n", id);
    printf("Description: ");
    scanf("%s", description);
    printf("Amount: ");
    scanf("%f", &amount);

    struct tm* timeinfo = localtime(&timestamp);
    printf("Timestamp: %s", asctime(timeinfo));

    pthread_mutex_lock(&transaction_mutex);
    transactions[num_transactions].id = id;
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].timestamp = timestamp;
    num_transactions++;
    pthread_mutex_unlock(&transaction_mutex);

    return NULL;
}

void print_transactions() {
    pthread_mutex_lock(&transaction_mutex);
    for (int i = 0; i < num_transactions; i++) {
        printf("Transaction %d:\n", transactions[i].id);
        printf("Description: %s\n", transactions[i].description);
        printf("Amount: $%.2f\n", transactions[i].amount);
        printf("Timestamp: %s\n\n", ctime(&transactions[i].timestamp));
    }
    pthread_mutex_unlock(&transaction_mutex);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].id = rand() % MAX_THREADS;
        transactions[i].amount = rand() % 100;
    }

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, add_transaction, (void*) &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_transactions();

    return 0;
}