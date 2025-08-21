//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_STRING_LENGTH 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    char occupation[MAX_STRING_LENGTH];
    float salary;
} Record;

int loadData(const char *filename, Record records[], int max_records) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    int count = 0;
    while (count < max_records && fscanf(file, "%99[^,], %d, %99[^,], %f\n",
            records[count].name, &records[count].age, records[count].occupation, &records[count].salary) == 4) {
        count++;
    }

    fclose(file);
    return count;
}

void displayRecords(Record records[], int count) {
    printf("Name\t\tAge\tOccupation\tSalary\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-15s %d\t%-15s %.2f\n", records[i].name, records[i].age, records[i].occupation, records[i].salary);
    }
}

void findAverageSalary(Record records[], int count) {
    float totalSalary = 0;
    for (int i = 0; i < count; i++) {
        totalSalary += records[i].salary;
    }
    printf("Average Salary: %.2f\n", totalSalary / count);
}

void findOccupations(Record records[], int count) {
    int occupationCount[MAX_RECORDS] = {0};
    char occupations[MAX_RECORDS][MAX_STRING_LENGTH];
    int uniqueOccupations = 0;

    for (int i = 0; i < count; i++) {
        int found = 0;
        for (int j = 0; j < uniqueOccupations; j++) {
            if (strcmp(records[i].occupation, occupations[j]) == 0) {
                occupationCount[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(occupations[uniqueOccupations], records[i].occupation);
            occupationCount[uniqueOccupations] = 1;
            uniqueOccupations++;
        }
    }

    printf("Occupations and their counts:\n");
    for (int i = 0; i < uniqueOccupations; i++) {
        printf("%s: %d\n", occupations[i], occupationCount[i]);
    }
}

void sortBySalary(Record records[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (records[j].salary > records[j + 1].salary) {
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    printf("Records sorted by salary:\n");
    displayRecords(records, count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <datafile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Record records[MAX_RECORDS];
    int recordCount = loadData(argv[1], records, MAX_RECORDS);
    if (recordCount < 0) {
        return EXIT_FAILURE;
    }

    displayRecords(records, recordCount);
    findAverageSalary(records, recordCount);
    findOccupations(records, recordCount);
    sortBySalary(records, recordCount);

    return EXIT_SUCCESS;
}