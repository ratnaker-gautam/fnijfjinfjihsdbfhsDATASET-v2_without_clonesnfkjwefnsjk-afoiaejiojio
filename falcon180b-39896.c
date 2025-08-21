//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 100
#define MAX_PRICE 1000

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} Item;

void read_items(Item items[]) {
    FILE *fp;
    char line[MAX_NAME_LEN];
    int count = 0;

    fp = fopen("items.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open items.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_NAME_LEN, fp)!= NULL) {
        if (count >= MAX_ITEMS) {
            printf("Error: too many items in items.txt\n");
            exit(1);
        }

        strcpy(items[count].name, line);
        items[count].price = 0.0;
        count++;
    }

    fclose(fp);
}

void print_menu(Item items[]) {
    int i;

    printf("=== Menu ===\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].price > 0.0) {
            printf("%s - $%.2f\n", items[i].name, items[i].price);
        }
    }
}

void process_order(Item items[], float total) {
    printf("=== Order ===\n");
    printf("Total: $%.2f\n", total);
}

int main() {
    Item items[MAX_ITEMS];
    float total = 0.0;
    int choice;

    read_items(items);

    while (1) {
        printf("\n");
        print_menu(items);
        printf("\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for visiting our cafe!\n");
            break;
        } else if (choice >= 1 && choice <= MAX_ITEMS) {
            if (items[choice - 1].price == 0.0) {
                printf("Sorry, %s is not available.\n", items[choice - 1].name);
            } else {
                total += items[choice - 1].price;
                printf("You ordered %s.\n", items[choice - 1].name);
            }
        } else {
            printf("Invalid choice.\n");
        }
    }

    process_order(items, total);

    return 0;
}