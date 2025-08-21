//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int quantity) {
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;
    num_stocks++;
}

void print_stocks() {
    printf("Name\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void sort_stocks(int (*compare)(const void*, const void*)) {
    qsort(stocks, num_stocks, sizeof(Stock), compare);
}

int compare_name(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int compare_price(const void* a, const void* b) {
    return (*(double*)a > *(double*)b) - (*(double*)a < *(double*)b);
}

int compare_quantity(const void* a, const void* b) {
    return (*(int*)b - *(int*)a);
}

int main() {
    add_stock("Apple", 132.45, 100);
    add_stock("Google", 1010.11, 50);
    add_stock("Microsoft", 254.12, 75);

    print_stocks();

    sort_stocks(compare_name);
    printf("Sorted by name:\n");
    print_stocks();

    sort_stocks(compare_price);
    printf("Sorted by price:\n");
    print_stocks();

    sort_stocks(compare_quantity);
    printf("Sorted by quantity:\n");
    print_stocks();

    return 0;
}