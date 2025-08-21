//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: irregular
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
    char line[80];
    int i = 0;

    fp = fopen("menu.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open menu file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_ITEMS) {
            printf("Error: Too many items in menu.\n");
            exit(1);
        }
        strcpy(menu[i].name, line);
        i++;
    }

    num_items = i;
    fclose(fp);
}

void display_menu(void) {
    int i;

    printf("\nCafe Menu:\n");
    for (i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu[i].name, atof(menu[i].price));
    }
}

void take_order(void) {
    int choice;
    char name[MAX_NAME_LEN];
    float total = 0.0;

    printf("\nEnter your name: ");
    scanf("%s", name);

    while (1) {
        display_menu();
        printf("\nEnter your choice (1-%d): ", num_items);
        scanf("%d", &choice);

        if (choice < 1 || choice > num_items) {
            printf("Invalid choice. Try again.\n");
        } else {
            total += atof(menu[choice-1].price);
            printf("\nYou ordered %s for $%.2f.\n", menu[choice-1].name, atof(menu[choice-1].price));
        }

        printf("\nDo you want to order more? (y/n): ");
        char c = toupper(getchar());
        if (c == 'N') {
            break;
        }
    }

    printf("\nThank you, %s! Your total bill is $%.2f.\n", name, total);
}

int main(void) {
    read_menu();
    take_order();

    return 0;
}