//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    char name[50];
    char account_number[20];
    double balance;
};

int main() {
    // Create an array of accounts
    struct account accounts[100];

    // Initialize the accounts
    for (int i = 0; i < 100; i++) {
        strcpy(accounts[i].name, "");
        strcpy(accounts[i].account_number, "");
        accounts[i].balance = 0.0;
    }

    // Read the input file
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), input_file) != NULL) {
        // Parse the line
        char *name = strtok(line, ",");
        char *account_number = strtok(NULL, ",");
        double balance = atof(strtok(NULL, ","));

        // Find the account
        int account_index = -1;
        for (int i = 0; i < 100; i++) {
            if (strcmp(accounts[i].account_number, account_number) == 0) {
                account_index = i;
                break;
            }
        }

        // If the account does not exist, create it
        if (account_index == -1) {
            strcpy(accounts[account_index].name, name);
            strcpy(accounts[account_index].account_number, account_number);
            accounts[account_index].balance = balance;
        } else {
            // Update the account
            accounts[account_index].balance = balance;
        }
    }

    // Close the input file
    fclose(input_file);

    // Write the output file
    FILE *output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }

    for (int i = 0; i < 100; i++) {
        if (strcmp(accounts[i].name, "") != 0) {
            fprintf(output_file, "%s,%s,%.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
        }
    }

    // Close the output file
    fclose(output_file);

    return 0;
}