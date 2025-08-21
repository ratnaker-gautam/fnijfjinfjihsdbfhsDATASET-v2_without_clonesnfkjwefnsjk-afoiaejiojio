//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    int age;
    char email[50];
} Person;

void displayMenu();
void addEntry(FILE *file);
void displayEntries(FILE *file);
void deleteEntry(FILE *file);
void findEntry(FILE *file);
void saveEntries(FILE *file, Person people[], int count);
void loadEntries(FILE *file, Person people[], int *count);

int main() {
    FILE *file;
    Person people[MAX_ENTRIES];
    int count = 0;
    char filename[] = "people.txt";
    int choice;

    file = fopen(filename, "a+");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    loadEntries(file, people, &count);

    while (1) {
        displayMenu();
        printf("Choose an option (1-5) or 0 to exit: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addEntry(file);
                break;
            case 2:
                displayEntries(file);
                break;
            case 3:
                deleteEntry(file);
                break;
            case 4:
                findEntry(file);
                break;
            case 0:
                fclose(file);
                return EXIT_SUCCESS;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    fclose(file);
    return EXIT_SUCCESS;
}

void displayMenu() {
    printf("\n--- Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. Display Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Find Entry\n");
    printf("0. Exit\n");
}

void addEntry(FILE *file) {
    Person newPerson;

    printf("Enter name: ");
    scanf("%s", newPerson.name);
    printf("Enter age: ");
    scanf("%d", &newPerson.age);
    printf("Enter email: ");
    scanf("%s", newPerson.email);

    fprintf(file, "%s,%d,%s\n", newPerson.name, newPerson.age, newPerson.email);
    fflush(file);  // Ensure data is written to the file immediately
    printf("Entry added successfully!\n");
}

void displayEntries(FILE *file) {
    char line[MAX_LINE_LENGTH];
    rewind(file);
    
    printf("\n--- List of Entries ---\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
}

void deleteEntry(FILE *file) {
    Person people[MAX_ENTRIES];
    char nameToDelete[50];
    int count = 0;

    rewind(file);
    loadEntries(file, people, &count);
    
    printf("Enter the name of the entry to delete: ");
    scanf("%s", nameToDelete);

    FILE *tempFile = fopen("temp.txt", "w");
    for (int i = 0; i < count; i++) {
        if (strcmp(people[i].name, nameToDelete) != 0) {
            fprintf(tempFile, "%s,%d,%s\n", people[i].name, people[i].age, people[i].email);
        } else {
            printf("Deleted entry: %s, %d, %s\n", people[i].name, people[i].age, people[i].email);
        }
    }
    fclose(tempFile);
    
    // Replace the original file with the temp file
    remove("people.txt");
    rename("temp.txt", "people.txt");
}

void findEntry(FILE *file) {
    Person people[MAX_ENTRIES];
    char nameToFind[50];
    int count = 0;

    rewind(file);
    loadEntries(file, people, &count);
    
    printf("Enter the name of the entry to find: ");
    scanf("%s", nameToFind);

    for (int i = 0; i < count; i++) {
        if (strcmp(people[i].name, nameToFind) == 0) {
            printf("Found entry: %s, %d, %s\n", people[i].name, people[i].age, people[i].email);
            return;
        }
    }
    printf("Entry with the name '%s' not found.\n", nameToFind);
}

void loadEntries(FILE *file, Person people[], int *count) {
    char line[MAX_LINE_LENGTH];
    *count = 0;

    while (fgets(line, sizeof(line), file) && *count < MAX_ENTRIES) {
        sscanf(line, "%49[^,],%d,%49[^\n]", people[*count].name, &people[*count].age, people[*count].email);
        (*count)++;
    }
}