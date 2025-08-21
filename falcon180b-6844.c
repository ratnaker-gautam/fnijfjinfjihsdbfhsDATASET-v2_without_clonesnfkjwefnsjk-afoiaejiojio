//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

struct stock {
    char name[20];
    double price;
    int volume;
};

struct day {
    time_t timestamp;
    struct stock stocks[MAX_STOCKS];
};

void print_stock(struct stock s) {
    printf("%-20s $%.2f %d\n", s.name, s.price, s.volume);
}

void print_day(struct day d) {
    printf("Day: %s\n", ctime(&d.timestamp));
    for (int i = 0; i < d.stocks[i].name[0]; i++) {
        print_stock(d.stocks[i]);
    }
}

int main() {
    srand(time(NULL));
    struct stock stocks[MAX_STOCKS];
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = 'A' + i;
        stocks[i].price = rand() % 1000;
        stocks[i].volume = rand() % 1000000;
    }
    struct day days[MAX_DAYS];
    for (int i = 0; i < MAX_DAYS; i++) {
        days[i].timestamp = time(NULL) + i * 86400;
        for (int j = 0; j < MAX_STOCKS; j++) {
            days[i].stocks[j].price = stocks[j].price;
            days[i].stocks[j].volume = stocks[j].volume;
        }
    }
    int choice;
    while (true) {
        printf("1. View stocks\n2. View stock history\n3. Exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            for (int i = 0; i < MAX_STOCKS; i++) {
                print_stock(stocks[i]);
            }
        } else if (choice == 2) {
            printf("Enter stock name: ");
            char name[20];
            scanf("%s", name);
            int index = -1;
            for (int i = 0; i < MAX_STOCKS; i++) {
                if (strcmp(name, stocks[i].name) == 0) {
                    index = i;
                    break;
                }
            }
            if (index!= -1) {
                for (int i = 0; i < MAX_DAYS; i++) {
                    print_stock(days[i].stocks[index]);
                }
            } else {
                printf("Stock not found.\n");
            }
        } else if (choice == 3) {
            exit(0);
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}