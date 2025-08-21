//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENTRIES 100

typedef struct {
    char description[50];
    float amount;
    char type; // 'e' for expense, 'i' for income
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} FinancePlanner;

void addEntry(FinancePlanner *planner) {
    if (planner->count >= MAX_ENTRIES) {
        printf("Maximum entries reached! Unable to add more.\n");
        return;
    }

    Entry newEntry;
    printf("Enter description: ");
    getchar(); // to consume leftover newline
    fgets(newEntry.description, sizeof(newEntry.description), stdin);
    newEntry.description[strcspn(newEntry.description, "\n")] = 0; // Remove newline
    
    printf("Enter amount: ");
    scanf("%f", &newEntry.amount);
    
    printf("Enter type (e for expense, i for income): ");
    getchar(); // to consume leftover newline
    scanf("%c", &newEntry.type);

    planner->entries[planner->count] = newEntry;
    planner->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(FinancePlanner *planner) {
    if (planner->count == 0) {
        printf("No entries to display.\n");
        return;
    }
    
    printf("\nEntries:\n");
    printf("%-30s %-10s %-8s\n", "Description", "Amount", "Type");
    printf("----------------------------------------------------------\n");
    
    for (int i = 0; i < planner->count; i++) {
        printf("%-30s %-10.2f %-8c\n", planner->entries[i].description, planner->entries[i].amount, planner->entries[i].type);
    }
}

float calculateTotal(FinancePlanner *planner, char type) {
    float total = 0.0;
    for (int i = 0; i < planner->count; i++) {
        if (planner->entries[i].type == type) {
            total += planner->entries[i].amount;
        }
    }
    return total;
}

void viewSummary(FinancePlanner *planner) {
    float totalIncome = calculateTotal(planner, 'i');
    float totalExpense = calculateTotal(planner, 'e');
    float balance = totalIncome - totalExpense;
    
    printf("\nFinancial Summary:\n");
    printf("Total Income: %.2f\n", totalIncome);
    printf("Total Expenses: %.2f\n", totalExpense);
    printf("Balance: %.2f\n", balance);
}

void saveToFile(FinancePlanner *planner) {
    FILE *file = fopen("finance_data.txt", "w");
    if (!file) {
        printf("Failed to open file for writing!\n");
        return;
    }

    for (int i = 0; i < planner->count; i++) {
        fprintf(file, "%s %.2f %c\n", planner->entries[i].description, planner->entries[i].amount, planner->entries[i].type);
    }
    fclose(file);
    printf("Data saved successfully to finance_data.txt!\n");
}

void loadFromFile(FinancePlanner *planner) {
    FILE *file = fopen("finance_data.txt", "r");
    if (!file) {
        printf("No previous data found!\n");
        return;
    }

    while (fscanf(file, "%49s %f %c", planner->entries[planner->count].description, &planner->entries[planner->count].amount, &planner->entries[planner->count].type) == 3) {
        planner->count++;
    }
    fclose(file);
    printf("Data loaded successfully!\n");
}

void displayMenu(FinancePlanner *planner) {
    int choice;
    do {
        printf("\nPersonal Finance Planner Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. View Summary\n");
        printf("4. Save Entries to File\n");
        printf("5. Load Entries from File\n");
        printf("6. Exit\n");
        printf("Select an option: ");
        
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addEntry(planner);
                break;
            case 2:
                viewEntries(planner);
                break;
            case 3:
                viewSummary(planner);
                break;
            case 4:
                saveToFile(planner);
                break;
            case 5:
                loadFromFile(planner);
                break;
            case 6:
                printf("Exiting the planner. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
        
    } while (choice != 6);
}

int main() {
    FinancePlanner planner;
    planner.count = 0;

    loadFromFile(&planner);
    displayMenu(&planner);
    return 0;
}