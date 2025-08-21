//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/mman.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

struct record {
    char name[20];
    int age;
    float salary;
    char address[50];
};

int main() {
    // Create a database with 100 records
    struct record records[MAX_RECORDS];
    for (int i = 0; i < MAX_RECORDS; i++) {
        // Generate a random name, age, and salary
        sprintf(records[i].name, "Person %d", i);
        records[i].age = (int)(rand() % 100) + 1;
        records[i].salary = (float)(rand() % 1000) + 1;
        // Generate a random address
        char address[50];
        for (int j = 0; j < 50; j++) {
            address[j] = (char)(rand() % 26) + 'A';
        }
        strcpy(records[i].address, address);
    }

    // Open a file to store the database
    FILE *dbfile = fopen("database.dat", "wb");
    if (dbfile == NULL) {
        perror("Error opening database file");
        return 1;
    }

    // Write the database to the file
    for (int i = 0; i < MAX_RECORDS; i++) {
        fwrite(records[i].name, 1, 20, dbfile);
        fwrite(&records[i].age, 1, 4, dbfile);
        fwrite(&records[i].salary, 1, 4, dbfile);
        fwrite(records[i].address, 1, 50, dbfile);
    }

    // Close the file
    fclose(dbfile);

    // Open the file again in read-only mode
    dbfile = fopen("database.dat", "r");
    if (dbfile == NULL) {
        perror("Error opening database file");
        return 1;
    }

    // Read the database from the file
    for (int i = 0; i < MAX_RECORDS; i++) {
        fread(records[i].name, 1, 20, dbfile);
        fread(&records[i].age, 1, 4, dbfile);
        fread(&records[i].salary, 1, 4, dbfile);
        fread(records[i].address, 1, 50, dbfile);
    }

    // Print the database
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("Record %d:\n", i);
        printf("Name: %s\n", records[i].name);
        printf("Age: %d\n", records[i].age);
        printf("Salary: %f\n", records[i].salary);
        printf("Address: %s\n", records[i].address);
    }

    return 0;
}