//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: high level of detail
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_PRODUCTS 100

struct product {
    char name[50];
    int quantity;
    float price;
};

void addProduct(struct product* products, int numProducts, char name[50], int quantity, float price) {
    int i;
    for(i=0;i<numProducts;i++) {
        if(strcmp(products[i].name,name)==0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strcpy(products[numProducts].name,name);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void displayProducts(struct product* products, int numProducts) {
    int i;
    for(i=0;i<numProducts;i++) {
        printf("\nProduct Name: %s\nQuantity: %d\nPrice: %.2f\n",products[i].name,products[i].quantity,products[i].price);
    }
}

void purchaseProduct(struct product* products, int numProducts, char name[50], int quantity) {
    int i;
    for(i=0;i<numProducts;i++) {
        if(strcmp(products[i].name,name)==0) {
            if(products[i].quantity>=quantity) {
                products[i].quantity -= quantity;
                printf("\nPurchase Successful!\n");
            } else {
                printf("\nInsufficient Stock!\n");
            }
            return;
        }
    }
    printf("\nProduct Not Found!\n");
}

int main() {
    struct product products[MAX_PRODUCTS];
    int numProducts=0;

    addProduct(products,numProducts,"Paracetamol",100,10.50);
    addProduct(products,numProducts,"Ibuprofen",50,9.75);
    addProduct(products,numProducts,"Aspirin",25,8.25);

    displayProducts(products,numProducts);

    purchaseProduct(products,numProducts,"Paracetamol",20);
    purchaseProduct(products,numProducts,"Ibuprofen",30);

    displayProducts(products,numProducts);

    return 0;
}