//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Definition for a node in linked list for storing transactions
typedef struct TransactionNode {
    int id;
    float amount;
    char type[10]; // either "debit" or "credit"
    struct TransactionNode* next;
} TransactionNode;

// Function declarations
TransactionNode* createTransaction(int id, float amount, const char* type);
void insertTransaction(TransactionNode** head, int id, float amount, const char* type);
void displayTransactions(TransactionNode* node);
void summarizeTransactions(TransactionNode* node);
void freeTransactions(TransactionNode* node);
void convertToLower(char* str);

int main() {
    TransactionNode* head = NULL;
    
    // Simulated reading transactions
    insertTransaction(&head, 1, 150.75, "credit");
    insertTransaction(&head, 2, 50.00, "debit");
    insertTransaction(&head, 3, 200.40, "credit");
    insertTransaction(&head, 4, 75.25, "debit");
    insertTransaction(&head, 5, 1000.00, "credit");

    // Display all transactions
    printf("All Transactions:\n");
    displayTransactions(head);

    // Summarize transactions
    printf("\nSummary of Transactions:\n");
    summarizeTransactions(head);

    // Free allocated memory
    freeTransactions(head);
    
    return 0;
}

// Create a new transaction node
TransactionNode* createTransaction(int id, float amount, const char* type) {
    TransactionNode* newNode = (TransactionNode*)malloc(sizeof(TransactionNode));
    if (newNode == NULL) {
        perror("Failed to allocate memory for new transaction");
        exit(EXIT_FAILURE);
    }
    newNode->id = id;
    newNode->amount = amount;
    convertToLower(strcpy(newNode->type, type));
    newNode->next = NULL;
    return newNode;
}

// Insert a new transaction at the end of the list
void insertTransaction(TransactionNode** head, int id, float amount, const char* type) {
    TransactionNode* newNode = createTransaction(id, amount, type);
    if (*head == NULL) {
        *head = newNode;
    } else {
        TransactionNode* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Display all transactions
void displayTransactions(TransactionNode* node) {
    while (node != NULL) {
        printf("Transaction ID: %d | Type: %s | Amount: %.2f\n", node->id, node->type, node->amount);
        node = node->next;
    }
}

// Summarize the transactions
void summarizeTransactions(TransactionNode* node) {
    float totalCredit = 0.0f;
    float totalDebit = 0.0f;

    while (node != NULL) {
        if (strcmp(node->type, "credit") == 0) {
            totalCredit += node->amount;
        } else if (strcmp(node->type, "debit") == 0) {
            totalDebit += node->amount;
        }
        node = node->next;
    }
    
    printf("Total Credit: %.2f\n", totalCredit);
    printf("Total Debit: %.2f\n", totalDebit);
    printf("Net Balance: %.2f\n", totalCredit - totalDebit);
}

// Free the transaction linked list
void freeTransactions(TransactionNode* node) {
    TransactionNode* temp;
    while (node != NULL) {
        temp = node;
        node = node->next;
        free(temp);
    }
}

// Convert a string to lower case
void convertToLower(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}