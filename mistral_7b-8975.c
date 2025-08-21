//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_POINTS 100

typedef struct StockData {
    char symbol[MAX_SYMBOL_LENGTH];
    double prices[MAX_PRICE_POINTS];
    int num_prices;
} StockData;

void get_stock_data(StockData* stock, char* symbol) {
    FILE* file = fopen(symbol, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", symbol);
        return;
    }

    double price;
    int i = 0;
    while (fscanf(file, "%lf", &price) != EOF) {
        stock->prices[i] = price;
        i++;
        stock->num_prices++;
    }

    fclose(file);
}

void calculate_statistics(StockData* stock) {
    double sum = 0.0;
    double sum_square = 0.0;

    for (int i = 0; i < stock->num_prices; i++) {
        sum += stock->prices[i];
        sum_square += pow(stock->prices[i], 2);
    }

    double avg = sum / stock->num_prices;
    double stddev = sqrt(sum_square / stock->num_prices - pow(avg, 2));

    printf("Average price: %.2f\n", avg);
    printf("Standard deviation: %.2f\n", stddev);

    double moving_sum = 0.0;
    int moving_window_size = 5;

    for (int i = 0; i < stock->num_prices && i >= moving_window_size - 1; i++) {
        moving_sum += stock->prices[i];

        if (i >= moving_window_size) {
            double moving_avg = moving_sum / moving_window_size;
            printf("Moving average (window size %d): %.2f\n", moving_window_size, moving_avg);
            moving_sum -= stock->prices[i - moving_window_size + 1];
        }
    }
}

int main(int argc, char* argv[]) {
    StockData stock;

    if (argc < 2) {
        printf("Usage: %s <stock symbol>\n", argv[0]);
        return 1;
    }

    strcpy(stock.symbol, argv[1]);
    get_stock_data(&stock, stock.symbol);

    calculate_statistics(&stock);

    return 0;
}