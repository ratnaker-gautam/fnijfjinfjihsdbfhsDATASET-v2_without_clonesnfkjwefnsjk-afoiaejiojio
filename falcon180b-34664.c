//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define MAX_STOCKS 100
#define MAX_THREADS 10

typedef struct {
    char name[20];
    double price;
    int index;
} stock;

stock stocks[MAX_STOCKS];
int num_stocks = 0;

void *update_stock_price(void *arg) {
    int i = *(int *) arg;
    while (1) {
        sleep(5);
        stocks[i].price = rand() % 100;
        printf("Stock %s updated to $%.2f\n", stocks[i].name, stocks[i].price);
    }
    return NULL;
}

int main() {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0;
    }
    num_stocks = 0;

    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, 100, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (num_stocks >= MAX_STOCKS) {
            printf("Maximum number of stocks reached.\n");
            break;
        }
        strcpy(stocks[num_stocks].name, line);
        num_stocks++;
    }
    fclose(fp);

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    int j = 0;
    for (i = 0; i < num_stocks; i++) {
        thread_ids[j] = i;
        pthread_create(&threads[j], NULL, update_stock_price, &thread_ids[j]);
        j++;
        if (j >= MAX_THREADS) {
            break;
        }
    }

    for (i = 0; i < j; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}