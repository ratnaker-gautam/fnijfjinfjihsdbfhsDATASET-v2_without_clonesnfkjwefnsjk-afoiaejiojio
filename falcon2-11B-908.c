//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_QUANTITY 1000

typedef struct {
    char name[50];
    char category[50];
    int quantity;
    int price;
} item_t;

int main() {
    srand(time(NULL));

    item_t items[MAX_ITEMS];
    int num_items = 0;

    printf("Welcome to the Cyberpunk Medical Store Management System!\n");
    printf("Please input the name of the item you would like to add:\n");

    while (1) {
        char name[50];
        fgets(name, sizeof(name), stdin);
        char* token;
        token = strtok(name, " ");
        if (token == NULL) {
            break;
        }
        strcpy(items[num_items].name, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            items[num_items].quantity = rand() % MAX_QUANTITY;
            items[num_items].price = rand() % 1000;
        } else {
            items[num_items].quantity = atoi(token);
            items[num_items].price = rand() % 1000;
        }
        num_items++;
    }

    printf("Number of items added: %d\n", num_items);
    printf("The following items are currently in stock:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %d units - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }

    return 0;
}