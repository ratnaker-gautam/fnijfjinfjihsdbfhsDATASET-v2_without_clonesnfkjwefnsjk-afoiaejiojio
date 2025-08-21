//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define FILE_NAME "database.txt"

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Record;

void insertRecord(Record *records, int *count);
void displayRecords(Record *records, int count);
void saveToFile(Record *records, int count);
int loadFromFile(Record *records);
void searchRecord(Record *records, int count);

int main() {
    Record records[MAX_RECORDS];
    int recordCount = loadFromFile(records);
    int choice;

    while (1) {
        printf("\nDatabase Indexing System\n");
        printf("1. Insert Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Record\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input. Please enter a number between 1 and 4.\n");
            while(getchar() != '\n'); // Clear invalid input
            continue;
        }
        
        switch (choice) {
            case 1:
                insertRecord(records, &recordCount);
                saveToFile(records, recordCount);
                break;
            case 2:
                displayRecords(records, recordCount);
                break;
            case 3:
                searchRecord(records, recordCount);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void insertRecord(Record *records, int *count) {
    if (*count >= MAX_RECORDS) {
        fprintf(stderr, "Database is full! Cannot insert new record.\n");
        return;
    }

    printf("Enter name: ");
    getchar(); // Flush newline character from input buffer
    fgets(records[*count].name, NAME_LENGTH, stdin);
    records[*count].name[strcspn(records[*count].name, "\n")] = 0; // Remove newline

    printf("Enter phone number: ");
    fgets(records[*count].phone, PHONE_LENGTH, stdin);
    records[*count].phone[strcspn(records[*count].phone, "\n")] = 0; // Remove newline

    (*count)++;
    printf("Record inserted successfully.\n");
}

void displayRecords(Record *records, int count) {
    printf("\nRecords in Database:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Phone: %s\n", records[i].name, records[i].phone);
    }
}

void saveToFile(Record *records, int count) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for saving.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", records[i].name, records[i].phone);
    }
    fclose(file);
    printf("Records saved to file.\n");
}

int loadFromFile(Record *records) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for loading. Starting with an empty database.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%49[^,],%14[^\n]\n", records[count].name, records[count].phone) == 2) {
        count++;
    }
    fclose(file);
    printf("Loaded %d records from file.\n", count);
    return count;
}

void searchRecord(Record *records, int count) {
    char nameToSearch[NAME_LENGTH];
    printf("Enter the name to search: ");
    getchar(); // Flush newline character from input buffer
    fgets(nameToSearch, NAME_LENGTH, stdin);
    nameToSearch[strcspn(nameToSearch, "\n")] = 0; // Remove newline

    for (int i = 0; i < count; i++) {
        if (strcmp(records[i].name, nameToSearch) == 0) {
            printf("Record found: Name: %s, Phone: %s\n", records[i].name, records[i].phone);
            return;
        }
    }
    printf("Record not found.\n");
}