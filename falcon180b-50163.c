//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_STOCKS 100
#define MAX_THREADS 10

typedef struct {
    char name[20];
    float price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, float price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void print_stocks() {
    printf("Current stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

void* thread_func(void* arg) {
    int id = *(int*) arg;
    char thread_name[20] = {0};
    sprintf(thread_name, "Thread %d", id);
    pthread_setname_np(pthread_self(), thread_name);

    while (1) {
        sleep(1);
        print_stocks();
    }

    return NULL;
}

int main() {
    int i;

    add_stock("Apple", 150.00);
    add_stock("Google", 1000.00);
    add_stock("Amazon", 2000.00);

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_func, (void*) &i);
    }

    while (1) {
        sleep(1);
        print_stocks();
    }

    return 0;
}