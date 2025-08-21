//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define PRODUCTS 5

typedef struct {
    char name[30];
    int price;
} product;

void addProduct(product *products) {
    int i;
    for(i=0; i<MAX; i++) {
        if(products[i].name[0] == '\0') {
            break;
        }
    }
    printf("Enter product name: ");
    scanf("%s", products[i].name);
    printf("Enter product price: ");
    scanf("%d", &products[i].price);
}

void displayProducts(product *products) {
    int i;
    for(i=0; i<MAX; i++) {
        if(products[i].name[0]!= '\0') {
            printf("%s - $%d\n", products[i].name, products[i].price);
        }
    }
}

void order(product *products, int *quantity) {
    int i, j;
    for(i=0; i<MAX; i++) {
        if(products[i].name[0]!= '\0') {
            printf("%s - $%d\n", products[i].name, products[i].price);
        }
    }
    printf("Enter product number: ");
    scanf("%d", &j);
    printf("Enter quantity: ");
    scanf("%d", quantity);
}

void bill(int *quantity, product *products) {
    int i, total=0;
    for(i=0; i<MAX; i++) {
        if(products[i].name[0]!= '\0') {
            if(products[i].name[0] == (*quantity) % 10 + '0') {
                total += products[i].price * (*quantity);
                break;
            }
        }
    }
    printf("Total amount: $%d\n", total);
}

int main() {
    product products[MAX];
    int quantity;
    int i;
    for(i=0; i<MAX; i++) {
        products[i].name[0] = '\0';
    }
    addProduct(products);
    displayProducts(products);
    order(products, &quantity);
    bill(&quantity, products);
    return 0;
}