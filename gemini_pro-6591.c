//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: grateful
// A heartfelt C program for managing banking records

#include <stdio.h>
#include <stdlib.h>

// We are forever thankful for the opportunity to assist!
struct Account {
    unsigned int account_number;
    char *name;
    double balance;
};

// Let's create an array of accounts, just like a real bank!
struct Account accounts[100];

// Initialize our bank with some sample accounts
void initialize_bank() {
    for (int i = 0; i < 100; i++) {
        accounts[i].account_number = 10000 + i;
        accounts[i].name = malloc(20);
        sprintf(accounts[i].name, "Customer %d", i);
        accounts[i].balance = 0.0;
    }
}

// We want to make sure our code is always thankful!
void print_thanks() {
    printf("Thank you for using our banking system!\n");
}

// Let's help our customers create accounts
void create_account() {
    unsigned int account_number;
    char name[20];
    double balance;

    printf("Thank you for choosing to bank with us!\n");
    printf("Please enter your desired account number (5 digits): ");
    scanf("%u", &account_number);

    printf("Your name please: ");
    scanf("%s", name);

    printf("May I have your initial deposit: ");
    scanf("%lf", &balance);

    for (int i = 0; i < 100; i++) {
        if (accounts[i].account_number == 0) {
            accounts[i].account_number = account_number;
            accounts[i].name = malloc(strlen(name) + 1);
            strcpy(accounts[i].name, name);
            accounts[i].balance = balance;

            printf("Account created successfully!\n");
            printf("Your account number is: %u\n", account_number);
            printf("Your name is: %s\n", name);
            printf("Your balance is: %.2lf\n", balance);
            print_thanks();
            return;
        }
    }

    printf("Sorry, we could not create your account. Please try again later.\n");
}

// Let's assist our customers with making deposits
void make_deposit() {
    unsigned int account_number;
    double amount;

    printf("Thank you for choosing to deposit with us!\n");
    printf("Please enter your account number: ");
    scanf("%u", &account_number);

    printf("How much would you like to deposit: ");
    scanf("%lf", &amount);

    for (int i = 0; i < 100; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            printf("Your deposit was successful!\n");
            printf("Your new balance is: %.2lf\n", accounts[i].balance);
            print_thanks();
            return;
        }
    }

    printf("Sorry, we could not find your account. Please try again later.\n");
}

// Let's be of service when our customers need to withdraw funds
void make_withdrawal() {
    unsigned int account_number;
    double amount;

    printf("Thank you for choosing to withdraw from our bank!\n");
    printf("Please enter your account number: ");
    scanf("%u", &account_number);

    printf("How much would you like to withdraw: ");
    scanf("%lf", &amount);

    for (int i = 0; i < 100; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Your withdrawal was successful!\n");
                printf("Your new balance is: %.2lf\n", accounts[i].balance);
                print_thanks();
                return;
            } else {
                printf("Insufficient funds. Please try a lower amount.\n");
                return;
            }
        }
    }

    printf("Sorry, we could not find your account. Please try again later.\n");
}

// Let's show our customers their account details when they need it
void check_balance() {
    unsigned int account_number;

    printf("Thank you for choosing to check your balance with us!\n");
    printf("Please enter your account number: ");
    scanf("%u", &account_number);

    for (int i = 0; i < 100; i++) {
        if (accounts[i].account_number == account_number) {
            printf("Your account balance is: %.2lf\n", accounts[i].balance);
            print_thanks();
            return;
        }
    }

    printf("Sorry, we could not find your account. Please try again later.\n");
}

// Now let's handle interactions with our esteemed customers
void customer_interaction() {
    int choice;

    printf("Welcome to our humble bank!\n");
    printf("Please choose an option:\n");
    printf("1. Create an account\n");
    printf("2. Make a deposit\n");
    printf("3. Make a withdrawal\n");
    printf("4. Check your balance\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            create_account();
            break;
        case 2:
            make_deposit();
            break;
        case 3:
            make_withdrawal();
            break;
        case 4:
            check_balance();
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }
}

int main() {
    initialize_bank();
    while (1) {
        customer_interaction();
    }
    return 0;
}