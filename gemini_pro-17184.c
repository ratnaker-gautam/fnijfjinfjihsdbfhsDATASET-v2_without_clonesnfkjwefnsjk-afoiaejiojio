//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining the customer structure
typedef struct customer {
    char name[50];
    char address[100];
    char phone[20];
    float balance;
} customer;

// Function to create a new customer
customer* create_customer() {
    customer* new_customer = (customer*)malloc(sizeof(customer));
    printf("Enter customer name: ");
    scanf(" %[^\n]", new_customer->name);
    printf("Enter customer address: ");
    scanf(" %[^\n]", new_customer->address);
    printf("Enter customer phone: ");
    scanf(" %[^\n]", new_customer->phone);
    printf("Enter customer balance: ");
    scanf(" %f", &new_customer->balance);
    return new_customer;
}

// Function to deposit money into an account
void deposit_money(customer* c, float amount) {
    c->balance += amount;
    printf("Deposited %.2f into %s's account.\n", amount, c->name);
}

// Function to withdraw money from an account
void withdraw_money(customer* c, float amount) {
    if (amount > c->balance) {
        printf("Insufficient funds.\n");
    } else {
        c->balance -= amount;
        printf("Withdrew %.2f from %s's account.\n", amount, c->name);
    }
}

// Function to display customer information
void display_customer(customer* c) {
    printf("Customer Name: %s\n", c->name);
    printf("Customer Address: %s\n", c->address);
    printf("Customer Phone: %s\n", c->phone);
    printf("Customer Balance: %.2f\n", c->balance);
}

// Main function
int main() {
    // Creating an array of customers
    customer* customers[100];
    int num_customers = 0;
    
    // Displaying the menu
    while (1) {
        printf("\nBanking Record System\n");
        printf("1. Create New Customer\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Display Customer Information\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        int choice;
        scanf(" %d", &choice);
        
        // Handling the user's choice
        switch (choice) {
            case 1:
                // Creating a new customer
                customers[num_customers++] = create_customer();
                break;
            case 2:
                // Depositing money
                int cust_index;
                float amount;
                printf("Enter customer index: ");
                scanf(" %d", &cust_index);
                printf("Enter amount to deposit: ");
                scanf(" %f", &amount);
                deposit_money(customers[cust_index], amount);
                break;
            case 3:
                // Withdrawing money
                printf("Enter customer index: ");
                scanf(" %d", &cust_index);
                printf("Enter amount to withdraw: ");
                scanf(" %f", &amount);
                withdraw_money(customers[cust_index], amount);
                break;
            case 4:
                // Displaying customer information
                printf("Enter customer index: ");
                scanf(" %d", &cust_index);
                display_customer(customers[cust_index]);
                break;
            case 5:
                // Exiting the program
                printf("Thank you for using the Banking Record System.\n");
                return 0;
            default:
                // Handling invalid choices
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    }
    return 0;
}