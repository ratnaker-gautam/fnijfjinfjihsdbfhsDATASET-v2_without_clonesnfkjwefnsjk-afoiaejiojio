//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

struct stock {
    char name[50];
    double price;
    int volume;
    time_t timestamp;
};

struct stock stocks[MAX_STOCKS];

int main() {
    int i, j, n_stocks = 0;
    double total_volume = 0.0;
    time_t current_time;
    FILE *fp;

    srand(time(NULL));

    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = rand() % 1000;
        stocks[i].volume = rand() % 10000;
        stocks[i].timestamp = time(NULL);
        n_stocks++;
    }

    printf("Total number of stocks: %d\n", n_stocks);
    printf("Stock Name\tPrice\tVolume\tTimestamp\n");

    for (i = 0; i < n_stocks; i++) {
        printf("%s\t%.2f\t%d\t%s", stocks[i].name, stocks[i].price, stocks[i].volume, ctime(&stocks[i].timestamp));
    }

    printf("\nEnter the name of the stock you want to track: ");
    scanf("%s", stocks[0].name);

    fp = fopen("stock_data.txt", "w");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fprintf(fp, "Stock Name\tPrice\tVolume\tTimestamp\n");

    for (i = 0; i < n_stocks; i++) {
        if (strcmp(stocks[i].name, stocks[0].name) == 0) {
            fprintf(fp, "%s\t%.2f\t%d\t%s", stocks[i].name, stocks[i].price, stocks[i].volume, ctime(&stocks[i].timestamp));
        }
    }

    fclose(fp);

    return 0;
}