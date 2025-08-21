//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

struct Stock {
    char name[MAX_NAME_LEN];
    float price;
    time_t lastUpdate;
};

struct Stock stocks[MAX_STOCKS];

void updateStock(int index) {
    FILE *file = fopen("stocks.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to read stocks file.\n");
        return;
    }

    char line[100];
    fgets(line, sizeof(line), file); // read header

    int i = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        char name[MAX_NAME_LEN];
        char priceStr[MAX_PRICE_LEN];
        sscanf(line, "%s %s", name, priceStr);

        if (strcmp(name, stocks[index].name) == 0) {
            stocks[index].price = atof(priceStr);
            stocks[index].lastUpdate = time(NULL);
            break;
        }
        i++;
    }

    fclose(file);
}

void printStocks() {
    printf("%-20s %-10s %-20s\n", "Name", "Price", "Last Updated");

    time_t now = time(NULL);

    for (int i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].lastUpdate > now - 3600) { // only show stocks updated in the last hour
            printf("%-20s $%.2f %-20s\n", stocks[i].name, stocks[i].price, ctime(&stocks[i].lastUpdate));
        }
    }
}

int main() {
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
    }

    updateStock(0); // update the first stock

    while (1) {
        printStocks();
        sleep(60); // check for updates every minute
        updateStock(0);
    }

    return 0;
}