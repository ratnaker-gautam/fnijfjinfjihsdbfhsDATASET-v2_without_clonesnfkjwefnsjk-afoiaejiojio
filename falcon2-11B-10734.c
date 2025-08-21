//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <assert.h>

// Define the CSV format string
const char* CSV_FORMAT = "%s\t%s\t%s\n";

// Define a struct to represent a row in the CSV file
typedef struct {
    char* name;
    char* age;
    char* gender;
} Row;

// Function to read a CSV row from standard input and return it as a Row struct
Row readCSVRow() {
    Row row;

    // Read the name field
    char name[50];
    printf(CSV_FORMAT, "Name:", name, "");
    fgets(name, sizeof(name), stdin);

    // Trim whitespace from the beginning and end of the name
    name[strcspn(name, "\n")] = '\0';

    // Read the age field
    char age[10];
    printf(CSV_FORMAT, "Age:", age, "");
    fgets(age, sizeof(age), stdin);

    // Trim whitespace from the beginning and end of the age
    age[strcspn(age, "\n")] = '\0';

    // Read the gender field
    char gender[10];
    printf(CSV_FORMAT, "Gender:", gender, "");
    fgets(gender, sizeof(gender), stdin);

    // Trim whitespace from the beginning and end of the gender
    gender[strcspn(gender, "\n")] = '\0';

    // Return the row as a Row struct
    return row;
}

// Function to write a CSV row to standard output
void writeCSVRow(Row row) {
    printf(CSV_FORMAT, row.name, row.age, row.gender);
}

// Main function
int main() {
    Row row;
    while (true) {
        row = readCSVRow();
        writeCSVRow(row);
    }
    return 0;
}