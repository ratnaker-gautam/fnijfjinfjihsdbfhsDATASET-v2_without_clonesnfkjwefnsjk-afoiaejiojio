//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants for maximum entries
#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define DESCRIPTION_LENGTH 100

// Structure to hold financial entry details
typedef struct {
    char name[NAME_LENGTH];
    char description[DESCRIPTION_LENGTH];
    double amount;
    time_t date;
} Entry;

// Structure to hold the financial planner details
typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} FinancialPlanner;

// Function prototypes
void initializePlanner(FinancialPlanner *planner);
void addEntry(FinancialPlanner *planner);
void displayEntries(const FinancialPlanner *planner);
void analyzeExpenses(const FinancialPlanner *planner);
void saveToFile(const FinancialPlanner *planner);
void loadFromFile(FinancialPlanner *planner);

int main() {
    FinancialPlanner planner;
    initializePlanner(&planner);
    loadFromFile(&planner);

    int choice;
    do {
        printf("\n--- Futuristic Personal Finance Planner ---\n");
        printf("1. Add Financial Entry\n");
        printf("2. Display Financial Entries\n");
        printf("3. Analyze Expenses\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("0. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume leftover newline character
        
        switch (choice) {
            case 1:
                addEntry(&planner);
                break;
            case 2:
                displayEntries(&planner);
                break;
            case 3:
                analyzeExpenses(&planner);
                break;
            case 4:
                saveToFile(&planner);
                break;
            case 5:
                loadFromFile(&planner);
                break;
            case 0:
                printf("Exiting the planner. Stay fiscally fit!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

// Initialize the financial planner
void initializePlanner(FinancialPlanner *planner) {
    planner->count = 0;
}

// Add a new entry to the planner
void addEntry(FinancialPlanner *planner) {
    if (planner->count >= MAX_ENTRIES) {
        printf("Maximum entry limit reached. Cannot add more entries.\n");
        return;
    }

    Entry *newEntry = &planner->entries[planner->count];
    printf("Enter entry name: ");
    fgets(newEntry->name, NAME_LENGTH, stdin);
    strtok(newEntry->name, "\n"); // Remove newline character

    printf("Enter entry description: ");
    fgets(newEntry->description, DESCRIPTION_LENGTH, stdin);
    strtok(newEntry->description, "\n"); // Remove newline character

    printf("Enter amount: ");
    scanf("%lf", &newEntry->amount);
    getchar(); // Consume leftover newline character

    newEntry->date = time(NULL); // Set current date/time
    planner->count++;
    printf("New entry added successfully!\n");
}

// Display all entries made in the planner
void displayEntries(const FinancialPlanner *planner) {
    if (planner->count == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < planner->count; i++) {
        Entry entry = planner->entries[i];
        char dateBuffer[26];
        struct tm *tm_info;

        tm_info = localtime(&entry.date);
        strftime(dateBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);

        printf("Entry %d:\n", i + 1);
        printf("   Name: %s\n", entry.name);
        printf("   Description: %s\n", entry.description);
        printf("   Amount: $%.2f\n", entry.amount);
        printf("   Date: %s\n", dateBuffer);
    }
}

// Analyze expenses and provide summary report
void analyzeExpenses(const FinancialPlanner *planner) {
    if (planner->count == 0) {
        printf("No entries to analyze.\n");
        return;
    }

    double totalExpenses = 0.0;
    for (int i = 0; i < planner->count; i++) {
        totalExpenses += planner->entries[i].amount;
    }

    printf("Total Expenses: $%.2f\n", totalExpenses);
    printf("Average Expense: $%.2f\n", totalExpenses / planner->count);
}

// Save the entries to a file
void saveToFile(const FinancialPlanner *planner) {
    FILE *file = fopen("finance_planner.dat", "wb");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }
    fwrite(planner, sizeof(FinancialPlanner), 1, file);
    fclose(file);
    printf("Finance planner saved successfully!\n");
}

// Load entries from a file
void loadFromFile(FinancialPlanner *planner) {
    FILE *file = fopen("finance_planner.dat", "rb");
    if (file == NULL) {
        printf("No saved data found. Starting fresh!\n");
        return;
    }
    fread(planner, sizeof(FinancialPlanner), 1, file);
    fclose(file);
    printf("Finance planner loaded successfully!\n");
}