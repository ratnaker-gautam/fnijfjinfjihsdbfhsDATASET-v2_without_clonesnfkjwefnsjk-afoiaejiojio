//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_LENGTH 20
#define MAX_VOLUME_LENGTH 20
#define MAX_CHANGE_LENGTH 20
#define MAX_PERCENT_CHANGE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int volume;
    double change;
    double percent_change;
} stock_t;

void read_stocks(stock_t stocks[])
{
    FILE *file = fopen("stocks.txt", "r");
    if (file == NULL) {
        printf("Error reading stocks file.\n");
        exit(1);
    }

    int count = 0;
    while (fscanf(file, "%s %s %.2f %d %.2f %.2f\n", stocks[count].name, stocks[count].symbol, &stocks[count].price, &stocks[count].volume, &stocks[count].change, &stocks[count].percent_change)!= EOF) {
        count++;
    }

    fclose(file);
}

void print_stocks(stock_t stocks[])
{
    printf("Name\tSymbol\tPrice\tVolume\tChange\t% Change\n");

    for (int i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            printf("%-20s %-10s $%.2f %10d $%.2f %.2f%%\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume, stocks[i].change, stocks[i].percent_change);
        }
    }
}

int main()
{
    stock_t stocks[MAX_STOCKS];

    read_stocks(stocks);
    print_stocks(stocks);

    return 0;
}