//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for the database
typedef struct {
    char name[100];
    int age;
} Person;

// Function to create a new database file
void createDatabase(char* filename) {
    FILE* dbFile = fopen(filename, "w");
    if (dbFile == NULL) {
        printf("Error: Unable to open database file.\n");
        exit(1);
    }
    
    // Write the database structure definition to the file
    fprintf(dbFile, "typedef struct {\n");
    fprintf(dbFile, "    char name[100];\n");
    fprintf(dbFile, "    int age;\n");
    fprintf(dbFile, "}\n");
    fprintf(dbFile, "Person;\n");
    
    // Close the database file
    fclose(dbFile);
}

// Function to insert data into the database
void insertData(char* filename, const char* name, int age) {
    FILE* dbFile = fopen(filename, "a");
    if (dbFile == NULL) {
        printf("Error: Unable to open database file.\n");
        exit(1);
    }
    
    // Write the data to the file
    fprintf(dbFile, "Person *newPerson = (Person*)malloc(sizeof(Person));\n");
    fprintf(dbFile, "strcpy(newPerson->name, \"%s\");\n", name);
    fprintf(dbFile, "newPerson->age = %d;\n", age);
    fprintf(dbFile, "free(newPerson);\n");
    
    // Close the database file
    fclose(dbFile);
}

// Function to query the database
void queryDatabase(char* filename) {
    FILE* dbFile = fopen(filename, "r");
    if (dbFile == NULL) {
        printf("Error: Unable to open database file.\n");
        exit(1);
    }
    
    // Read the data from the file
    char buffer[100];
    while (fgets(buffer, sizeof(buffer), dbFile)!= NULL) {
        // Print the data to the console
        printf("Name: %s\n", buffer);
    }
    
    // Close the database file
    fclose(dbFile);
}

int main() {
    // Create a new database file
    createDatabase("database.c");
    
    // Insert data into the database
    insertData("database.c", "John Doe", 25);
    
    // Query the database
    queryDatabase("database.c");
    
    // Free the memory used by the database file
    free("database.c");
    
    return 0;
}