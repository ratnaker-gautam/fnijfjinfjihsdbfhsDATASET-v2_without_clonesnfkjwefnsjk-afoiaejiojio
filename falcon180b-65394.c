//Falcon-180B DATASET v1.0 Category: Data mining ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to print all permutations of a given string
void permute(char* str, int left, int right) {
    // Base case: if left index is greater than or equal to right index, we have printed all permutations
    if (left >= right) {
        printf("%s\n", str);
        return;
    }

    // Recursive case: swap characters and generate permutations
    for (int i = left; i <= right; i++) {
        str[left] = str[i];
        permute(str, left + 1, right);
    }
}

// Function to mine data from a CSV file
void mine_data(FILE* file) {
    // Read in the data from the CSV file
    char line[512];
    while (fgets(line, sizeof(line), file)) {
        // Split the line into individual fields
        char* token = strtok(line, ",");
        while (token!= NULL) {
            // Print all permutations of the field
            permute(token, 0, strlen(token) - 1);
            // Move to next field
            token = strtok(NULL, ",");
        }
    }
}

int main() {
    // Open the CSV file for reading
    FILE* file = fopen("data.csv", "r");

    // Check if file was opened successfully
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Mine data from the CSV file
    mine_data(file);

    // Close the CSV file
    fclose(file);

    return 0;
}