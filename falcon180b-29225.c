//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_COMPANIES 10
#define MAX_NAME_LEN 50
#define MAX_SHARES 1000000

struct company {
    char name[MAX_NAME_LEN];
    double price;
    int total_shares;
    int available_shares;
};

struct company companies[NUM_COMPANIES];

void *buy_shares(void *arg) {
    int company_id = *(int *)arg;
    printf("Buying shares in %s...\n", companies[company_id].name);
    sleep(1);
    companies[company_id].available_shares--;
    printf("Bought 1 share in %s\n", companies[company_id].name);
}

void *sell_shares(void *arg) {
    int company_id = *(int *)arg;
    printf("Selling shares in %s...\n", companies[company_id].name);
    sleep(1);
    companies[company_id].available_shares++;
    printf("Sold 1 share in %s\n", companies[company_id].name);
}

int main() {
    int i;
    for (i = 0; i < NUM_COMPANIES; i++) {
        strcpy(companies[i].name, "Company");
        companies[i].price = 10.0;
        companies[i].total_shares = 1000000;
        companies[i].available_shares = companies[i].total_shares;
    }

    int thread_id;
    pthread_t thread[NUM_COMPANIES];

    for (i = 0; i < NUM_COMPANIES; i++) {
        thread_id = i;
        pthread_create(&thread[i], NULL, buy_shares, (void *)&thread_id);
        printf("Buying shares in %s...\n", companies[i].name);
        sleep(1);
    }

    for (i = 0; i < NUM_COMPANIES; i++) {
        pthread_join(thread[i], NULL);
    }

    for (i = 0; i < NUM_COMPANIES; i++) {
        thread_id = i;
        pthread_create(&thread[i], NULL, sell_shares, (void *)&thread_id);
        printf("Selling shares in %s...\n", companies[i].name);
        sleep(1);
    }

    for (i = 0; i < NUM_COMPANIES; i++) {
        pthread_join(thread[i], NULL);
    }

    return 0;
}