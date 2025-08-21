//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef struct {
    char symbol[5];
    double last_price;
    double change_percent;
} Stock;

void read_file(char *filename, Stock stocks[], int capacity) {
    FILE *file = fopen(filename, "r");
    int index = 0;

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    while (fscanf(file, "%s %lf %lf", stocks[index].symbol, &stocks[index].last_price, &stocks[index].change_percent) != EOF && index < capacity - 1) {
        index++;
    }

    fclose(file);
}

void print_stocks(Stock stocks[], int count) {
    printf("%-5s %-15s %-10s %-10s %s\n", "Symbol", "Last Price", "Change %", "% Change", "");

    for (int i = 0; i < count; i++) {
        double change_percent_str[10];
        sprintf(change_percent_str, "%.2f", stocks[i].change_percent);

        printf("%-5s $%.2f %-10s %-10s %s\n", stocks[i].symbol, stocks[i].last_price, stocks[i].change_percent > 0 ? "+" : "", change_percent_str, change_percent_str[0] == '+' ? "Up" : "Down");
    }
}

int main() {
    int capacity = 50;
    int count = 0;
    Stock stocks[capacity];

    char filename[100] = "stocks.txt";

    read_file(filename, stocks, capacity);
    count = sizeof(stocks) / sizeof(Stock);

    print_stocks(stocks, count);

    return 0;
}