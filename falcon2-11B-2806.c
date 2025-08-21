//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

struct Product {
    int id;
    char name[50];
    int price;
    int quantity;
};

void displayProducts() {
    struct Product product[10];
    int i;

    printf("Product Inventory System\n");
    for (i = 0; i < 10; i++) {
        printf("ID: %d, Name: %s, Price: %d, Quantity: %d\n", product[i].id, product[i].name, product[i].price, product[i].quantity);
    }
}

int main() {
    struct Product product[10];
    int i, choice;

    printf("Welcome to the Product Inventory System!\n");

    for (i = 0; i < 10; i++) {
        product[i].id = i;
        product[i].name[0] = 'A' + i;
        product[i].price = 10;
        product[i].quantity = 0;
    }

    while (1) {
        displayProducts();
        printf("Enter choice: 1 to add a product, 2 to update a product, 3 to delete a product, 4 to display all products, 5 to exit:\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int id, price, quantity;
                char name[50];

                printf("Enter product ID: ");
                scanf("%d", &id);
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter product price: ");
                scanf("%d", &price);
                printf("Enter product quantity: ");
                scanf("%d", &quantity);

                product[id - 1].id = id;
                strcpy(product[id - 1].name, name);
                product[id - 1].price = price;
                product[id - 1].quantity = quantity;
                break;
            }
            case 2: {
                int id, price, quantity;
                char name[50];

                printf("Enter product ID: ");
                scanf("%d", &id);
                printf("Enter new product name: ");
                scanf("%s", name);
                printf("Enter new product price: ");
                scanf("%d", &price);
                printf("Enter new product quantity: ");
                scanf("%d", &quantity);

                product[id - 1].id = id;
                strcpy(product[id - 1].name, name);
                product[id - 1].price = price;
                product[id - 1].quantity = quantity;
                break;
            }
            case 3: {
                int id;

                printf("Enter product ID: ");
                scanf("%d", &id);

                if (id >= 0 && id < 10) {
                    product[id].id = -1;
                }
                break;
            }
            case 4: {
                displayProducts();
                break;
            }
            case 5: {
                printf("Thank you for using the Product Inventory System!\n");
                return 0;
            }
            default: {
                printf("Invalid choice.\n");
            }
        }
    }

    return 0;
}