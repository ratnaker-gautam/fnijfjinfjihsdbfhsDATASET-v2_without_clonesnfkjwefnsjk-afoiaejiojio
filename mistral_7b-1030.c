//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#define MAX_ORDER 10

typedef struct {
    char code;
    char name[20];
    float price;
} MenuItem;

MenuItem menu[] = {
    {'A', "Tea", 5.50},
    {'B', "Coffee", 6.00},
    {'C', "Hot Chocolate", 7.50},
    {'D', "Smoothie", 8.50},
    {'E', "Sandwich", 10.00},
    {'F', "Burger", 12.00},
    {'G', "Pizza", 15.00},
    {'H', "Salad", 11.50},
    {'I', "Pasta", 13.50},
    {'J', "Soup", 7.00}
};

float bill[MAX_ORDER];
int order_count = 0;

void display_menu() {
    printf("\n========== MENU ==========\n");
    for (int i = 0; i < 10; i++) {
        printf("%c. %s - Rs.%.2f\n", menu[i].code, menu[i].name, menu[i].price);
    }
}

void take_order() {
    char order;
    if (order_count >= MAX_ORDER) {
        printf("\nMaximum order limit reached!\n");
        return;
    }

    display_menu();
    scanf("%c", &order);

    for (int i = 0; i < 10; i++) {
        if (menu[i].code == order) {
            bill[order_count] = menu[i].price;
            order_count++;
            break;
        }
    }
}

void print_bill() {
    float total = 0;

    printf("\n========== BILL ==========\n");
    for (int i = 0; i < order_count; i++) {
        printf("%s - Rs.%.2f\n", menu[i_find_order(i)].name, bill[i]);
        total += bill[i];
    }

    printf("\n========== TOTAL ==========\nTotal Bill: Rs.%.2f", total);
}

int i_find_order(int index) {
    for (int i = 0; i < 10; i++) {
        if (bill[i] != 0) {
            if (index == i) {
                return i;
            }
        }
    }
    return -1;
}

int main() {
    int choice;

    do {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                take_order();
                break;
            case 2:
                print_bill();
                order_count = 0;
                break;
            case 0:
                printf("\nThank you for visiting our Cafe!\n");
                exit(0);
            default:
                printf("\nInvalid choice!\n");
                break;
        }
    } while (1);

    return 0;
}