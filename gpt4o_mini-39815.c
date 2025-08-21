//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    int age;
} Record;

void load_data(Record records[], int *count);
void display_data(const Record records[], int count);
void search_by_name(const Record records[], int count, const char *name);
void search_by_age(const Record records[], int count, int age);
void save_data(const Record records[], int count);

int main() {
    Record records[MAX_RECORDS];
    int count = 0;
    int choice;
    char search_name[MAX_NAME_LEN];
    int search_age;

    load_data(records, &count);

    while (1) {
        printf("\n--- Data Mining Menu ---\n");
        printf("1. Display all records\n");
        printf("2. Search by name\n");
        printf("3. Search by age\n");
        printf("4. Save data\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after scanf

        switch (choice) {
            case 1:
                display_data(records, count);
                break;
            case 2:
                printf("Enter name to search: ");
                fgets(search_name, sizeof(search_name), stdin);
                search_name[strcspn(search_name, "\n")] = 0; // Remove newline
                search_by_name(records, count, search_name);
                break;
            case 3:
                printf("Enter age to search: ");
                scanf("%d", &search_age);
                search_by_age(records, count, search_age);
                break;
            case 4:
                save_data(records, count);
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    return 0;
}

void load_data(Record records[], int *count) {
    FILE *file = fopen("data.txt", "r");
    if (!file) {
        printf("Error opening data file. Starting with empty records.\n");
        return;
    }
    while (fscanf(file, "%49[^,],%99[^,],%d\n", records[*count].name, records[*count].email, &records[*count].age) == 3) {
        (*count)++;
    }
    fclose(file);
}

void display_data(const Record records[], int count) {
    if (count == 0) {
        printf("No records to display.\n");
        return;
    }
    printf("\n--- Records ---\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Email: %s, Age: %d\n", records[i].name, records[i].email, records[i].age);
    }
}

void search_by_name(const Record records[], int count, const char *name) {
    int found = 0;
    printf("\nSearching for name: %s\n", name);
    for (int i = 0; i < count; i++) {
        if (strcasecmp(records[i].name, name) == 0) {
            printf("Found: Name: %s, Email: %s, Age: %d\n", records[i].name, records[i].email, records[i].age);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found for name: %s\n", name);
    }
}

void search_by_age(const Record records[], int count, int age) {
    int found = 0;
    printf("\nSearching for age: %d\n", age);
    for (int i = 0; i < count; i++) {
        if (records[i].age == age) {
            printf("Found: Name: %s, Email: %s, Age: %d\n", records[i].name, records[i].email, records[i].age);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found for age: %d\n", age);
    }
}

void save_data(const Record records[], int count) {
    FILE *file = fopen("data.txt", "w");
    if (!file) {
        printf("Error saving data to file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d\n", records[i].name, records[i].email, records[i].age);
    }
    fclose(file);
    printf("Data saved successfully.\n");
}