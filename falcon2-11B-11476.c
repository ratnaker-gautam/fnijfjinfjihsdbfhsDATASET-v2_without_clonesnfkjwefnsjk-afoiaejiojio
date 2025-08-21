//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000
#define MAX_COLUMN_LENGTH 1000

typedef struct {
    char name[MAX_COLUMN_LENGTH];
    char age[MAX_COLUMN_LENGTH];
    char gender[MAX_COLUMN_LENGTH];
    char occupation[MAX_COLUMN_LENGTH];
} Person;

typedef struct {
    char name[MAX_COLUMN_LENGTH];
    char age[MAX_COLUMN_LENGTH];
    char gender[MAX_COLUMN_LENGTH];
    char occupation[MAX_COLUMN_LENGTH];
    int rows;
    int columns;
} CSV;

void parseLine(char* line, Person* person) {
    strcpy(person->name, line);
    strcpy(person->age, &line[strlen(person->name) + 1]);
    strcpy(person->gender, &line[strlen(person->name) + 1 + strlen(person->age)]);
    strcpy(person->occupation, &line[strlen(person->name) + 1 + strlen(person->age) + strlen(person->gender)]);
}

int main() {
    FILE* csvFile = fopen("data.csv", "r");
    if (csvFile == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    CSV csvData;
    csvData.rows = 0;
    csvData.columns = 0;
    memset(csvData.name, '\0', MAX_COLUMN_LENGTH);
    memset(csvData.age, '\0', MAX_COLUMN_LENGTH);
    memset(csvData.gender, '\0', MAX_COLUMN_LENGTH);
    memset(csvData.occupation, '\0', MAX_COLUMN_LENGTH);

    Person person;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, csvFile)) {
        if (csvData.rows == 0) {
            csvData.rows = 1;
            csvData.columns = strlen(line);
        } else if (csvData.rows == 1) {
            csvData.columns = strlen(line);
        }

        parseLine(line, &person);
        csvData.rows++;
    }

    fclose(csvFile);
    printf("CSV file has %d rows and %d columns\n", csvData.rows, csvData.columns);
    printf("Name: %s\nAge: %s\nGender: %s\nOccupation: %s\n", csvData.name, csvData.age, csvData.gender, csvData.occupation);
    return 0;
}