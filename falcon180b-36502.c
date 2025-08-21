//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} item;

item menu[MAX_ITEMS];
int num_items;

void read_menu(void) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("menu.txt", "r");

    if (fp == NULL) {
        printf("Error: Cannot open menu file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(menu[i].name, line);
        i++;
    }

    num_items = i;

    fclose(fp);
}

void print_menu(void) {
    int i;

    for (i = 0; i < num_items; i++) {
        printf("%d. %s - $%s\n", i+1, menu[i].name, menu[i].price);
    }
}

void add_order(int item_num, int quantity) {
    char order[100];
    int total_price = 0;

    printf("Enter order name: ");
    scanf("%s", order);

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    total_price = atoi(menu[item_num-1].price) * quantity;

    printf("Total price for %s: $%d\n", order, total_price);
}

int main() {
    read_menu();
    print_menu();

    int choice;
    while (1) {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting...\n");
            return 0;
        } else if (choice > 0 && choice <= num_items) {
            add_order(choice, 1);
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}