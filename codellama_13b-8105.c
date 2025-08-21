//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: detailed
/*
 * C Data Mining Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Data structure to represent a transaction
typedef struct {
    int item_id;
    int quantity;
    double price;
} transaction_t;

// Function to calculate the support of a transaction
double calculate_support(transaction_t* transactions, int num_transactions) {
    int support = 0;
    for (int i = 0; i < num_transactions; i++) {
        support += transactions[i].quantity;
    }
    return (double)support / num_transactions;
}

// Function to calculate the confidence of a transaction
double calculate_confidence(transaction_t* transactions, int num_transactions, int item_id) {
    int confidence = 0;
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].item_id == item_id) {
            confidence++;
        }
    }
    return (double)confidence / num_transactions;
}

// Function to find the association rules
void find_association_rules(transaction_t* transactions, int num_transactions) {
    for (int i = 0; i < num_transactions; i++) {
        for (int j = i + 1; j < num_transactions; j++) {
            if (transactions[i].item_id == transactions[j].item_id) {
                double support = calculate_support(transactions, num_transactions);
                double confidence = calculate_confidence(transactions, num_transactions, transactions[i].item_id);
                if (support >= 0.5 && confidence >= 0.5) {
                    printf("Association rule: %d -> %d (support: %f, confidence: %f)\n",
                        transactions[i].item_id, transactions[j].item_id, support, confidence);
                }
            }
        }
    }
}

int main() {
    transaction_t transactions[] = {
        {1, 1, 10},
        {2, 2, 20},
        {3, 1, 30},
        {4, 1, 40},
        {5, 2, 50},
        {6, 1, 60},
        {7, 2, 70},
        {8, 1, 80},
        {9, 1, 90},
        {10, 2, 100},
    };
    int num_transactions = sizeof(transactions) / sizeof(transaction_t);
    find_association_rules(transactions, num_transactions);
    return 0;
}