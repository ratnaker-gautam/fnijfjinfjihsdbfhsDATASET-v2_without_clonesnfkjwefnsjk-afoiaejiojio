//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define INDEX_SIZE 26 // Assuming index by first letter of names A-Z

typedef struct {
    char name[50];
    int age;
    char email[50];
} Record;

typedef struct {
    char first_letter;
    int record_index[MAX_RECORDS];
    int record_count;
} IndexEntry;

IndexEntry index_table[INDEX_SIZE];
Record records[MAX_RECORDS];
int record_count = 0;

void initializeIndex() {
    for (int i = 0; i < INDEX_SIZE; i++) {
        index_table[i].first_letter = 'A' + i;
        index_table[i].record_count = 0;
    }
}

int getIndex(char first_letter) {
    return first_letter - 'A';
}

void addRecord(char *name, int age, char *email) {
    if (record_count >= MAX_RECORDS) {
        printf("Record limit reached!\n");
        return;
    }
    strcpy(records[record_count].name, name);
    records[record_count].age = age;
    strcpy(records[record_count].email, email);

    int idx = getIndex(name[0]);
    index_table[idx].record_index[index_table[idx].record_count] = record_count;
    index_table[idx].record_count++;

    record_count++;
}

void displayRecord(Record record) {
    printf("Name: %s, Age: %d, Email: %s\n", record.name, record.age, record.email);
}

void searchByInitial(char initial) {
    if (initial < 'A' || initial > 'Z') {
        printf("Invalid initial. Please use a letter A-Z.\n");
        return;
    }

    int idx = getIndex(initial);
    if (index_table[idx].record_count == 0) {
        printf("No records found starting with %c.\n", initial);
        return;
    }

    printf("Records starting with %c:\n", initial);
    for (int i = 0; i < index_table[idx].record_count; i++) {
        displayRecord(records[index_table[idx].record_index[i]]);
    }
}

void saveToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < record_count; i++) {
        fprintf(file, "%s,%d,%s\n", records[i].name, records[i].age, records[i].email);
    }
    fclose(file);
    printf("Records saved to %s\n", filename);
}

void loadFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file!\n");
        return;
    }
    
    char line[150];
    while (fgets(line, sizeof(line), file) && record_count < MAX_RECORDS) {
        char name[50], email[50];
        int age;
        sscanf(line, "%49[^,],%d,%49[^,\n]", name, &age, email);
        addRecord(name, age, email);
    }
    fclose(file);
}

void displayAllRecords() {
    printf("All Records:\n");
    for (int i = 0; i < record_count; i++) {
        displayRecord(records[i]);
    }
}

int main() {
    initializeIndex();

    addRecord("Alice", 30, "alice@example.com");
    addRecord("Bob", 25, "bob@example.com");
    addRecord("Charlie", 35, "charlie@example.com");
    addRecord("David", 28, "david@example.com");
    addRecord("Eve", 22, "eve@example.com");
    
    displayAllRecords();

    searchByInitial('A');
    searchByInitial('B');
    searchByInitial('C');
    searchByInitial('Z'); // Testing non-existing initial

    saveToFile("records.txt");

    // Loading back from file and displaying
    loadFromFile("records.txt");
    displayAllRecords();

    return 0;
}