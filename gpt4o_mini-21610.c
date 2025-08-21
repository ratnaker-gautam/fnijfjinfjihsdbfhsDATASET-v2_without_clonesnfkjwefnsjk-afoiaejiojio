//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    char type[10]; // "income" or "expense"
} Transaction;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int count;
} PersonalFinance;

// Function prototypes
void addTransaction(PersonalFinance *pf);
void viewTransactions(PersonalFinance pf);
double calculateBalance(PersonalFinance pf);
void saveTransactionsToFile(PersonalFinance pf);
void loadTransactionsFromFile(PersonalFinance *pf);
void displayMenu();

int main() {
    PersonalFinance personalFinance = { .count = 0 };
    loadTransactionsFromFile(&personalFinance);
    
    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTransaction(&personalFinance);
                break;
            case 2:
                viewTransactions(personalFinance);
                break;
            case 3:
                printf("Current Balance: %.2f\n", calculateBalance(personalFinance));
                break;
            case 4:
                saveTransactionsToFile(personalFinance);
                printf("Transactions saved to file.\n");
                break;
            case 0:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);
    
    return 0;
}

void displayMenu() {
    printf("\nPersonal Finance Planner\n");
    printf("1. Add Transaction\n");
    printf("2. View Transactions\n");
    printf("3. Calculate Balance\n");
    printf("4. Save Transactions\n");
    printf("0. Exit\n");
}

void addTransaction(PersonalFinance *pf) {
    if (pf->count >= MAX_TRANSACTIONS) {
        printf("Transaction limit reached. Cannot add more transactions.\n");
        return;
    }

    printf("Enter name of transaction: ");
    getchar(); // To clear the newline from previous input
    fgets(pf->transactions[pf->count].name, MAX_NAME_LENGTH, stdin);
    pf->transactions[pf->count].name[strcspn(pf->transactions[pf->count].name, "\n")] = '\0'; // Remove newline

    printf("Enter amount (positive for income, negative for expense): ");
    scanf("%lf", &pf->transactions[pf->count].amount);

    if (pf->transactions[pf->count].amount >= 0) {
        strcpy(pf->transactions[pf->count].type, "income");
    } else {
        strcpy(pf->transactions[pf->count].type, "expense");
    }

    pf->count++;
    printf("Transaction added successfully!\n");
}

void viewTransactions(PersonalFinance pf) {
    if (pf.count == 0) {
        printf("No transactions to display.\n");
        return;
    }

    printf("\nTransactions:\n");
    for (int i = 0; i < pf.count; i++) {
        printf("%d. %s: %.2f (%s)\n", i + 1, pf.transactions[i].name, pf.transactions[i].amount, pf.transactions[i].type);
    }
}

double calculateBalance(PersonalFinance pf) {
    double balance = 0;
    for (int i = 0; i < pf.count; i++) {
        balance += pf.transactions[i].amount;
    }
    return balance;
}

void saveTransactionsToFile(PersonalFinance pf) {
    FILE *file = fopen("transactions.txt", "w");

    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < pf.count; i++) {
        fprintf(file, "%s,%lf,%s\n", pf.transactions[i].name, pf.transactions[i].amount, pf.transactions[i].type);
    }

    fclose(file);
}

void loadTransactionsFromFile(PersonalFinance *pf) {
    FILE *file = fopen("transactions.txt", "r");

    if (file == NULL) {
        printf("No previous transactions found.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%lf,%9[^,\n]\n", 
                  pf->transactions[pf->count].name, 
                  &pf->transactions[pf->count].amount, 
                  pf->transactions[pf->count].type) == 3) {
        pf->count++;
    }

    fclose(file);
}