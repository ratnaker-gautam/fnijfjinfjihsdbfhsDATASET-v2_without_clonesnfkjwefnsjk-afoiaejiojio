//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_PRICE_HISTORY 100

typedef struct {
    char name[20];
    double price;
    int price_history_index;
    double price_history[MAX_PRICE_HISTORY];
} Stock;

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    char input[100];
    char *token;
    int i;

    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0;
        stocks[i].price_history_index = 0;
    }

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        token = strtok(input, ",");
        if (token!= NULL &&!strcmp(token, "ADD")) {
            token = strtok(NULL, ",");
            if (token!= NULL) {
                if (num_stocks >= MAX_STOCKS) {
                    printf("ERROR: Maximum number of stocks reached.\n");
                } else {
                    strcpy(stocks[num_stocks].name, token);
                    num_stocks++;
                }
            }
        } else if (token!= NULL &&!strcmp(token, "UPDATE")) {
            token = strtok(NULL, ",");
            if (token!= NULL) {
                i = 0;
                while (i < num_stocks && strcmp(stocks[i].name, token)) {
                    i++;
                }
                if (i < num_stocks) {
                    token = strtok(NULL, ",");
                    if (token!= NULL) {
                        stocks[i].price = atof(token);
                        stocks[i].price_history_index = (stocks[i].price_history_index + 1) % MAX_PRICE_HISTORY;
                        stocks[i].price_history[stocks[i].price_history_index] = stocks[i].price;
                    }
                }
            }
        } else if (token!= NULL &&!strcmp(token, "REPORT")) {
            for (i = 0; i < num_stocks; i++) {
                printf("%s: $%.2f (Last updated: %s)\n", stocks[i].name, stocks[i].price, ctime(&stocks[i].price_history[stocks[i].price_history_index]));
            }
        }
    }

    return 0;
}