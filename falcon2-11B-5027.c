//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a database index
void createIndex(char* fileName, char* tableName) {
    // Open the file for writing
    FILE* fp = fopen(fileName, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return;
    }

    // Create the table
    fprintf(fp, "CREATE TABLE %s (\n", tableName);
    fprintf(fp, "  id INTEGER PRIMARY KEY,\n");
    fprintf(fp, "  name TEXT,\n");
    fprintf(fp, "  age INTEGER,\n");
    fprintf(fp, "  email TEXT,\n");
    fprintf(fp, "  address TEXT,\n");
    fprintf(fp, "  FOREIGN KEY (id) REFERENCES users(id)\n");
    fprintf(fp, ");\n");

    // Close the file
    fclose(fp);
}

// Function to insert a record into the database
void insertRecord(char* fileName, char* tableName, char* name, char* age, char* email, char* address) {
    // Open the file for writing
    FILE* fp = fopen(fileName, "a");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return;
    }

    // Insert the record into the table
    fprintf(fp, "INSERT INTO %s (name, age, email, address) VALUES ('%s', %d, '%s', '%s');\n", tableName, name, atoi(age), email, address);

    // Close the file
    fclose(fp);
}

int main() {
    // Example usage
    createIndex("employees.db", "employees");
    insertRecord("employees.db", "employees", "John", "30", "john@example.com", "123 Main St");
    insertRecord("employees.db", "employees", "Jane", "25", "jane@example.com", "456 Elm St");

    return 0;
}