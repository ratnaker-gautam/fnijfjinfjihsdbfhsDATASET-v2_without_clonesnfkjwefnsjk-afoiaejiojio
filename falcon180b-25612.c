//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CUSTOMERS 500
#define MAX_TRANSACTIONS 5000
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    char address[100];
    char phone[15];
    int account_id;
} Customer;

typedef struct {
    char name[50];
    char category[50];
    float price;
    int stock;
    int item_id;
} Item;

typedef struct {
    int transaction_id;
    Customer customer;
    Item item;
    float amount;
    char date[20];
} Transaction;

int main() {
    FILE *fp;
    fp = fopen("customer.txt", "rb");
    Customer customers[MAX_CUSTOMERS];
    int num_customers = 0;
    while (fread(&customers[num_customers], sizeof(Customer), 1, fp)!= 0) {
        num_customers++;
    }
    fclose(fp);

    fp = fopen("item.txt", "rb");
    Item items[MAX_ITEMS];
    int num_items = 0;
    while (fread(&items[num_items], sizeof(Item), 1, fp)!= 0) {
        num_items++;
    }
    fclose(fp);

    fp = fopen("transaction.txt", "rb");
    Transaction transactions[MAX_TRANSACTIONS];
    int num_transactions = 0;
    while (fread(&transactions[num_transactions], sizeof(Transaction), 1, fp)!= 0) {
        num_transactions++;
    }
    fclose(fp);

    // perform operations
    return 0;
}