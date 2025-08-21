//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CASES 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char detective[MAX_NAME_LENGTH];
    char suspects[MAX_CASES][MAX_NAME_LENGTH];
    int suspect_count;
} Case;

typedef struct {
    Case cases[MAX_CASES];
    int case_count;
} CaseDatabase;

void addCase(CaseDatabase *db) {
    if (db->case_count >= MAX_CASES) {
        printf("Database is full! Cannot add more cases.\n");
        return;
    }

    Case new_case;
    printf("Enter case name: ");
    fgets(new_case.name, MAX_NAME_LENGTH, stdin);
    new_case.name[strcspn(new_case.name, "\n")] = '\0'; // Remove newline

    printf("Enter case description: ");
    fgets(new_case.description, MAX_DESCRIPTION_LENGTH, stdin);
    new_case.description[strcspn(new_case.description, "\n")] = '\0'; // Remove newline

    printf("Enter detective's name: ");
    fgets(new_case.detective, MAX_NAME_LENGTH, stdin);
    new_case.detective[strcspn(new_case.detective, "\n")] = '\0'; // Remove newline

    new_case.suspect_count = 0;

    // Input suspects
    char add_suspect[MAX_NAME_LENGTH];
    while (1) {
        printf("Add a suspect (or type 'done' to finish): ");
        fgets(add_suspect, MAX_NAME_LENGTH, stdin);
        add_suspect[strcspn(add_suspect, "\n")] = '\0'; // Remove newline

        if (strcmp(add_suspect, "done") == 0) {
            break;
        }

        if (new_case.suspect_count < MAX_CASES) {
            strcpy(new_case.suspects[new_case.suspect_count], add_suspect);
            new_case.suspect_count++;
        } else {
            printf("Cannot add more suspects.\n");
        }
    }

    db->cases[db->case_count] = new_case;
    db->case_count++;
    printf("Case added successfully!\n");
}

void viewCases(CaseDatabase *db) {
    if (db->case_count == 0) {
        printf("No cases found in the database.\n");
        return;
    }

    for (int i = 0; i < db->case_count; i++) {
        Case *c = &db->cases[i];
        printf("\nCase #%d: %s\n", i + 1, c->name);
        printf("Description: %s\n", c->description);
        printf("Detective: %s\n", c->detective);
        printf("Suspects:\n");
        for (int j = 0; j < c->suspect_count; j++) {
            printf(" - %s\n", c->suspects[j]);
        }
    }
}

void saveDatabase(CaseDatabase *db) {
    FILE *file = fopen("cases.dat", "wb");
    if (!file) {
        printf("Error opening file for saving.\n");
        return;
    }
    fwrite(db, sizeof(CaseDatabase), 1, file);
    fclose(file);
    printf("Database saved successfully!\n");
}

void loadDatabase(CaseDatabase *db) {
    FILE *file = fopen("cases.dat", "rb");
    if (!file) {
        printf("No database to load.\n");
        return;
    }
    fread(db, sizeof(CaseDatabase), 1, file);
    fclose(file);
    printf("Database loaded successfully!\n");
}

int main() {
    CaseDatabase db;
    db.case_count = 0;

    int choice;
    do {
        printf("\n=== Sherlock Holmes Case Database ===\n");
        printf("1. Add Case\n");
        printf("2. View Cases\n");
        printf("3. Save Database\n");
        printf("4. Load Database\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline left by scanf

        switch (choice) {
            case 1:
                addCase(&db);
                break;
            case 2:
                viewCases(&db);
                break;
            case 3:
                saveDatabase(&db);
                break;
            case 4:
                loadDatabase(&db);
                break;
            case 5:
                printf("Exiting the program. Farewell!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}