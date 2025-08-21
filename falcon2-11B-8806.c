//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STORES 5
#define MAX_ITEMS 10
#define MAX_NAME 20
#define MAX_PRICE 10

struct store {
    char name[MAX_NAME];
    char address[MAX_NAME];
    char phone[MAX_NAME];
    int numItems;
    int totalPrice;
};

struct item {
    char name[MAX_NAME];
    int price;
};

struct store stores[MAX_STORES];
struct item items[MAX_ITEMS];

int main() {
    // Initialize the stores
    for(int i=0; i<MAX_STORES; i++) {
        strcpy(stores[i].name, "Store ");
        strcpy(stores[i].address, "Address ");
        strcpy(stores[i].phone, "Phone ");
        stores[i].numItems = 0;
        stores[i].totalPrice = 0;
    }
    
    // Initialize the items
    for(int i=0; i<MAX_ITEMS; i++) {
        items[i].name[0] = 'I';
        items[i].name[1] = 't';
        items[i].name[2] = 'e';
        items[i].name[3] ='m';
        items[i].name[4] = '\0';
        items[i].price = rand() % 100;
    }
    
    // Perform operations on the stores and items
    for(int i=0; i<MAX_STORES; i++) {
        printf("Store %d:\n", i+1);
        printf("Name: %s\n", stores[i].name);
        printf("Address: %s\n", stores[i].address);
        printf("Phone: %s\n", stores[i].phone);
        printf("Number of Items: %d\n", stores[i].numItems);
        printf("Total Price: %d\n\n", stores[i].totalPrice);
        
        for(int j=0; j<stores[i].numItems; j++) {
            printf("Item %d:\n", j+1);
            printf("Name: %s\n", items[j].name);
            printf("Price: %d\n\n", items[j].price);
        }
    }
    
    return 0;
}