//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10

typedef struct {
    char product[30];
    char category[30];
    double totalAmount;
    int count;
} ProductInfo;

ProductInfo products[MAX_PRODUCTS];
int productCount = 0;

void processLine(char *line) {
    char *token;
    const char delimiter[2] = ",";
    char *tokens[4];
    int tokenIndex = 0;

    token = strtok(line, delimiter);
    while (token != NULL && tokenIndex < 4) {
        tokens[tokenIndex++] = token;
        token = strtok(NULL, delimiter);
    }

    if (tokenIndex < 4) return; // Not enough tokens

    int found = 0;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].product, tokens[1]) == 0 && strcmp(products[i].category, tokens[2]) == 0) {
            products[i].totalAmount += atof(tokens[3]);
            products[i].count++;
            found = 1;
            break;
        }
    }

    if (!found && productCount < MAX_PRODUCTS) {
        strcpy(products[productCount].product, tokens[1]);
        strcpy(products[productCount].category, tokens[2]);
        products[productCount].totalAmount = atof(tokens[3]);
        products[productCount].count = 1;
        productCount++;
    }
}

void readDataFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), file); // Skip header

    while (fgets(line, sizeof(line), file)) {
        strtok(line, "\n"); // Remove newline character
        processLine(line);
    }

    fclose(file);
}

void printResults() {
    printf("Product Analysis:\n");
    printf("%-15s %-10s %-15s %-10s\n", "Product", "Category", "Total Amount", "Count");
    for (int i = 0; i < productCount; i++) {
        printf("%-15s %-10s $%-14.2f %-10d\n",
               products[i].product,
               products[i].category,
               products[i].totalAmount,
               products[i].count);
    }
}

int main() {
    readDataFromFile("customer_purchases.csv");
    printResults();
    return 0;
}