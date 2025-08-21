//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: paranoid
/*
 * Personal Finance Planner
 * A paranoid style program
 *
 * Created by: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_BUFFER 256

// Struct for storing financial information
typedef struct {
    char name[MAX_BUFFER];
    float amount;
    char category[MAX_BUFFER];
    char date[MAX_BUFFER];
} FinancialEntry;

// Struct for storing financial data
typedef struct {
    FinancialEntry entries[MAX_ENTRIES];
    int num_entries;
} FinancialData;

// Function to add an entry to the financial data
void addEntry(FinancialData* data, char* name, float amount, char* category, char* date) {
    if (data->num_entries >= MAX_ENTRIES) {
        printf("Error: Too many entries, cannot add more.\n");
        return;
    }

    // Copy the data into the next available entry
    strcpy(data->entries[data->num_entries].name, name);
    data->entries[data->num_entries].amount = amount;
    strcpy(data->entries[data->num_entries].category, category);
    strcpy(data->entries[data->num_entries].date, date);

    // Increment the number of entries
    data->num_entries++;
}

// Function to display the financial data
void displayData(FinancialData* data) {
    // Iterate through each entry and display it
    for (int i = 0; i < data->num_entries; i++) {
        printf("%s: %f (%s) - %s\n", data->entries[i].name, data->entries[i].amount, data->entries[i].category, data->entries[i].date);
    }
}

// Function to save the financial data to a file
void saveData(FinancialData* data, char* filename) {
    // Open the file for writing
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    // Iterate through each entry and write it to the file
    for (int i = 0; i < data->num_entries; i++) {
        fprintf(file, "%s: %f (%s) - %s\n", data->entries[i].name, data->entries[i].amount, data->entries[i].category, data->entries[i].date);
    }

    // Close the file
    fclose(file);
}

// Function to load the financial data from a file
void loadData(FinancialData* data, char* filename) {
    // Open the file for reading
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file for reading.\n");
        return;
    }

    // Clear the existing data
    data->num_entries = 0;

    // Iterate through each line of the file and add it to the data
    char line[MAX_BUFFER];
    while (fgets(line, MAX_BUFFER, file) != NULL) {
        // Parse the line into name, amount, category, and date
        char* name = strtok(line, ":");
        char* amount = strtok(NULL, " ");
        char* category = strtok(NULL, " ");
        char* date = strtok(NULL, "\n");

        // Add the entry to the data
        addEntry(data, name, atof(amount), category, date);
    }

    // Close the file
    fclose(file);
}

int main() {
    // Initialize the financial data
    FinancialData data;
    data.num_entries = 0;

    // Add some sample data
    addEntry(&data, "Salary", 5000.00, "Income", "2022-01-01");
    addEntry(&data, "Rent", 1500.00, "Expenses", "2022-01-01");
    addEntry(&data, "Groceries", 200.00, "Expenses", "2022-01-01");

    // Display the data
    displayData(&data);

    // Save the data to a file
    saveData(&data, "financial_data.txt");

    // Load the data from a file
    loadData(&data, "financial_data.txt");

    // Display the data again
    displayData(&data);

    return 0;
}