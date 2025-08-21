//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for storing customer data
typedef struct {
    int customerID;
    char name[50];
    float purchaseAmount;
} Customer;

// Function to load customer data from a file
int loadCustomerData(const char *filename, Customer **customers) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        return -1;
    }

    int count = 0;
    *customers = (Customer *) malloc(sizeof(Customer) * 100); // Initial allocation
    while (fscanf(file, "%d %49s %f", &((*customers)[count].customerID), (*customers)[count].name, &((*customers)[count].purchaseAmount)) != EOF) {
        count++;
        if (count % 100 == 0) {
            *customers = (Customer *) realloc(*customers, sizeof(Customer) * (count + 100));
        }
    }
    fclose(file);
    return count;
}

// Function to display customer data
void displayCustomers(Customer *customers, int count) {
    printf("%-10s %-20s %s\n", "ID", "Name", "Purchase Amount");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-20s %.2f\n", customers[i].customerID, customers[i].name, customers[i].purchaseAmount);
    }
}

// Function to compute total purchases
float computeTotalPurchases(Customer *customers, int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += customers[i].purchaseAmount;
    }
    return total;
}

// Function to find the maximum purchase
int findMaxPurchase(Customer *customers, int count) {
    float maxAmount = 0.0;
    int maxIndex = -1; // Hold the index of customer with the max purchase
    for (int i = 0; i < count; i++) {
        if (customers[i].purchaseAmount > maxAmount) {
            maxAmount = customers[i].purchaseAmount;
            maxIndex = i;
        }
    }
    return maxIndex;
}

// Function to save analysis output to a file
void saveAnalysis(const char *filename, float totalPurchases, int maxIndex, Customer *customers) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file for writing");
        return;
    }
    fprintf(file, "Total Purchases: %.2f\n", totalPurchases);
    fprintf(file, "Customer with Max Purchase:\n");
    fprintf(file, "ID: %d, Name: %s, Purchase Amount: %.2f\n", customers[maxIndex].customerID, customers[maxIndex].name, customers[maxIndex].purchaseAmount);
    fclose(file);
}

// Main function to run the data mining tasks
int main() {
    Customer *customers;
    int numCustomers = loadCustomerData("customers.txt", &customers);

    if (numCustomers < 0) {
        return 1;
    }

    printf("Loaded %d customers from file.\n", numCustomers);
    displayCustomers(customers, numCustomers);
    
    float totalPurchases = computeTotalPurchases(customers, numCustomers);
    int maxIndex = findMaxPurchase(customers, numCustomers);
    
    printf("\nTotal Purchase Amount: %.2f\n", totalPurchases);
    printf("Customer with Maximum Purchase:\n");
    printf("ID: %d, Name: %s, Purchase Amount: %.2f\n", 
           customers[maxIndex].customerID, customers[maxIndex].name, customers[maxIndex].purchaseAmount);

    // Save analysis result to a file
    saveAnalysis("analysis.txt", totalPurchases, maxIndex, customers);

    free(customers); // Clean up the allocated memory
    return 0;
}