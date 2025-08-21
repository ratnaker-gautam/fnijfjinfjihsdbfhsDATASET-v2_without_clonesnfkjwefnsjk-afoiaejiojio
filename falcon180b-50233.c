//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    char price[MAX_PRICE_LEN];
    int quantity;
} Item;

int main() {
    int num_items = 0;
    Item items[MAX_ITEMS];

    char input_buffer[1000];
    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        if (strlen(input_buffer) == 0) {
            continue;
        }

        char* token = strtok(input_buffer, ",");
        while (token!= NULL) {
            if (num_items >= MAX_ITEMS) {
                printf("Error: Maximum number of items reached.\n");
                exit(1);
            }

            strcpy(items[num_items].name, token);
            token = strtok(NULL, ",");

            strcpy(items[num_items].description, token);
            token = strtok(NULL, ",");

            strcpy(items[num_items].price, token);
            token = strtok(NULL, ",");

            items[num_items].quantity = atoi(token);

            num_items++;
        }
    }

    printf("Number of items: %d\n", num_items);

    for (int i = 0; i < num_items; i++) {
        printf("Name: %s\n", items[i].name);
        printf("Description: %s\n", items[i].description);
        printf("Price: $%s\n", items[i].price);
        printf("Quantity: %d\n\n", items[i].quantity);
    }

    return 0;
}