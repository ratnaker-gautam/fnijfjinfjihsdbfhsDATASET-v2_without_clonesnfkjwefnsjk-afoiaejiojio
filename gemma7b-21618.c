//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

struct Item {
    char name[50];
    int quantity;
    float price;
};

struct Customer {
    char name[50];
    int customer_id;
    char address[100];
};

void update_stock(struct Item *item, int quantity) {
    item->quantity += quantity;
}

void update_customer(struct Customer *customer, char *address) {
    strcpy(customer->address, address);
}

int main() {
    struct Item items[] = {
        {"Sherlock's Hat", 10, 20.0},
        {"Watson's Pipe", 5, 15.0},
        {"Lestrade's Coat", 7, 12.0}
    };

    struct Customer customers[] = {
        {"Mr. Holmes", 1, "221B Baker St."},
        {"Mr. Watson", 2, "221B Baker St."},
        {"Mr. Lestrade", 3, "121B Baker St."}
    };

    int item_index = 0;
    int customer_index = 0;

    // Case: A burglary at 221B Baker St.

    // Update the customer's address
    update_customer(&customers[1], "121B Baker St.");

    // Update the stock of Sherlock's Hat
    update_stock(&items[0], 15);

    // Print the updated information
    printf("**Item:**\n");
    for (int i = 0; i < 3; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }

    printf("\n**Customer:**\n");
    for (int i = 0; i < 3; i++) {
        printf("%s - %d - %s\n", customers[i].name, customers[i].customer_id, customers[i].address);
    }

    return 0;
}