//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>

struct stock {
    char name[100];
    int price;
    int volume;
    int open;
    int close;
};

void display_stock(struct stock* stock) {
    printf("Name: %s\n", stock->name);
    printf("Price: %d\n", stock->price);
    printf("Volume: %d\n", stock->volume);
    printf("Open: %d\n", stock->open);
    printf("Close: %d\n", stock->close);
}

void update_price(struct stock* stock) {
    int new_price = rand() % 1000;
    if (new_price > stock->close) {
        stock->price = new_price;
        stock->close = new_price;
    }
}

void update_volume(struct stock* stock) {
    int new_volume = rand() % 100;
    if (new_volume > stock->volume) {
        stock->volume = new_volume;
    }
}

void update_open(struct stock* stock) {
    int new_open = rand() % 1000;
    if (new_open > stock->open) {
        stock->open = new_open;
    }
}

int main() {
    struct stock apple = {"Apple", 1000, 10000, 1000, 9000};
    struct stock microsoft = {"Microsoft", 2000, 20000, 2000, 18000};

    printf("Initial Stock Prices:\n");
    display_stock(&apple);
    display_stock(&microsoft);

    update_price(&apple);
    update_volume(&apple);
    update_open(&apple);
    display_stock(&apple);

    update_price(&microsoft);
    update_volume(&microsoft);
    update_open(&microsoft);
    display_stock(&microsoft);

    return 0;
}