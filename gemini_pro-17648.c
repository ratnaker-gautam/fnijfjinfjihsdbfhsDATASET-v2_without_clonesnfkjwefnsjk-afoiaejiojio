//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define STOCK_COUNT 10
#define STOCK_NAME_LEN 20
#define MAX_PRICE 100.0

struct stock {
    char name[STOCK_NAME_LEN];
    double price;
};

struct app_state {
    struct stock stocks[STOCK_COUNT];
    int current_index;
};

void init_app_state(struct app_state *state) {
    for (int i = 0; i < STOCK_COUNT; i++) {
        snprintf(state->stocks[i].name, STOCK_NAME_LEN, "Stock %d", i);
        state->stocks[i].price = rand() / (RAND_MAX / MAX_PRICE);
    }
    state->current_index = 0;
}

void print_stock(struct stock *stock) {
    printf("%s: $%.2f\n", stock->name, stock->price);
}

void print_app_state(struct app_state *state) {
    printf("Current Stock: %s\n", state->stocks[state->current_index].name);
    for (int i = 0; i < STOCK_COUNT; i++) {
        print_stock(&state->stocks[i]);
    }
}

void update_stock_prices(struct app_state *state) {
    for (int i = 0; i < STOCK_COUNT; i++) {
        double delta = (rand() / (RAND_MAX / 0.1)) - 0.05;
        state->stocks[i].price += delta;
        if (state->stocks[i].price < 0.0) {
            state->stocks[i].price = 0.0;
        } else if (state->stocks[i].price > MAX_PRICE) {
            state->stocks[i].price = MAX_PRICE;
        }
    }
}

int main() {
    srand(time(NULL));

    struct app_state state;
    init_app_state(&state);

    while (1) {
        update_stock_prices(&state);
        print_app_state(&state);

        char input[10];
        printf("Enter a command (n/p/q): ");
        scanf("%s", input);

        if (strcmp(input, "n") == 0) {
            state.current_index = (state.current_index + 1) % STOCK_COUNT;
        } else if (strcmp(input, "p") == 0) {
            state.current_index = (state.current_index - 1 + STOCK_COUNT) % STOCK_COUNT;
        } else if (strcmp(input, "q") == 0) {
            break;
        }
    }

    return 0;
}