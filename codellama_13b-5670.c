//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: ephemeral
/*
 * Banking Record System Example Program in C
 *
 * A simple program that demonstrates the use of arrays and structures in C to store and manipulate
 * banking records.
 */

#include <stdio.h>
#include <string.h>

// Structure to represent a banking record
struct record {
    char name[50];
    char account_number[10];
    float balance;
};

// Function to display a banking record
void display_record(struct record rec) {
    printf("Name: %s\n", rec.name);
    printf("Account Number: %s\n", rec.account_number);
    printf("Balance: %.2f\n\n", rec.balance);
}

// Function to update a banking record
void update_record(struct record *rec, char *new_name, char *new_account_number, float new_balance) {
    strcpy(rec->name, new_name);
    strcpy(rec->account_number, new_account_number);
    rec->balance = new_balance;
}

int main() {
    // Declare an array of 5 banking records
    struct record records[5];

    // Initialize the records
    for (int i = 0; i < 5; i++) {
        strcpy(records[i].name, "John Doe");
        strcpy(records[i].account_number, "123456789");
        records[i].balance = 1000.00;
    }

    // Display the records
    for (int i = 0; i < 5; i++) {
        display_record(records[i]);
    }

    // Update the first record
    update_record(&records[0], "Jane Doe", "234567890", 2000.00);

    // Display the updated record
    display_record(records[0]);

    return 0;
}