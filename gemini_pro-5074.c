//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

struct customer {
    char name[50];
    char address[100];
    char phone[20];
    float balance;
};

void create_customer(struct customer *cust) {
    printf("Enter customer name: ");
    scanf("%s", cust->name);

    printf("Enter customer address: ");
    scanf("%s", cust->address);

    printf("Enter customer phone: ");
    scanf("%s", cust->phone);

    printf("Enter customer balance: ");
    scanf("%f", &cust->balance);
}

void display_customer(struct customer *cust) {
    printf("Customer name: %s\n", cust->name);
    printf("Customer address: %s\n", cust->address);
    printf("Customer phone: %s\n", cust->phone);
    printf("Customer balance: %.2f\n", cust->balance);
}

void deposit(struct customer *cust) {
    float amount;
    printf("Enter deposit amount: ");
    scanf("%f", &amount);
    cust->balance += amount;
}

void withdraw(struct customer *cust) {
    float amount;
    printf("Enter withdraw amount: ");
    scanf("%f", &amount);
    if (amount <= cust->balance) {
        cust->balance -= amount;
    } else {
        printf("Insufficient funds\n");
    }
}

void transfer(struct customer *sender, struct customer *receiver) {
    float amount;
    printf("Enter transfer amount: ");
    scanf("%f", &amount);
    if (amount <= sender->balance) {
        sender->balance -= amount;
        receiver->balance += amount;
    } else {
        printf("Insufficient funds\n");
    }
}

int main() {
    struct customer customers[100];
    int num_customers = 0;
    int choice;

    while (1) {
        printf("1. Create customer\n");
        printf("2. Display customer\n");
        printf("3. Deposit\n");
        printf("4. Withdraw\n");
        printf("5. Transfer\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_customer(&customers[num_customers]);
                num_customers++;
                break;
            case 2:
                int id;
                printf("Enter customer ID: ");
                scanf("%d", &id);
                if (id < num_customers) {
                    display_customer(&customers[id]);
                } else {
                    printf("Invalid customer ID\n");
                }
                break;
            case 3:
                int id2;
                printf("Enter customer ID: ");
                scanf("%d", &id2);
                if (id2 < num_customers) {
                    deposit(&customers[id2]);
                } else {
                    printf("Invalid customer ID\n");
                }
                break;
            case 4:
                int id3;
                printf("Enter customer ID: ");
                scanf("%d", &id3);
                if (id3 < num_customers) {
                    withdraw(&customers[id3]);
                } else {
                    printf("Invalid customer ID\n");
                }
                break;
            case 5:
                int id4, id5;
                printf("Enter sender customer ID: ");
                scanf("%d", &id4);
                printf("Enter receiver customer ID: ");
                scanf("%d", &id5);
                if (id4 < num_customers && id5 < num_customers) {
                    transfer(&customers[id4], &customers[id5]);
                } else {
                    printf("Invalid customer ID\n");
                }
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}