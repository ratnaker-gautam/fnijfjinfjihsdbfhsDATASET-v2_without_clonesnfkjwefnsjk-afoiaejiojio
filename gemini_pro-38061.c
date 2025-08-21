//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double price;
    double change;
} Stock;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    char buffer[256];
    int num_stocks = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        num_stocks++;
    }

    fclose(file);

    Stock *stocks = malloc(sizeof(Stock) * num_stocks);
    if (stocks == NULL) {
        perror("malloc");
        return 1;
    }

    file = fopen(argv[1], "r");
    int i = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *name = strtok(buffer, ",");
        char *price = strtok(NULL, ",");
        char *change = strtok(NULL, ",");

        stocks[i].name = strdup(name);
        stocks[i].price = atof(price);
        stocks[i].change = atof(change);

        i++;
    }

    fclose(file);

    printf("Stock Market Tracker\n");
    printf("--------------------\n");
    printf("%-20s %-10s %-10s\n", "Name", "Price", "Change");
    for (i = 0; i < num_stocks; i++) {
        printf("%-20s $%-10.2f %-10.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }

    free(stocks);

    return 0;
}