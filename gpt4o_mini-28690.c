//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_LINE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char city[MAX_NAME_LENGTH];
    float salary;
} Record;

// Function to read CSV file and populate records
int read_csv(const char *filename, Record records[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file %s\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < MAX_RECORDS) {
        char *token = strtok(line, ",");
        if (token != NULL) {
            strncpy(records[count].name, token, MAX_NAME_LENGTH);
            token = strtok(NULL, ",");
            records[count].age = atoi(token ? token : "0");
            token = strtok(NULL, ",");
            strncpy(records[count].city, token, MAX_NAME_LENGTH);
            token = strtok(NULL, ",");
            records[count].salary = atof(token ? token : "0.0");
            count++;
        }
    }

    fclose(file);
    return count;
}

// Function to display records
void display_records(Record records[], int count) {
    printf("Name\t\tAge\tCity\t\tSalary\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-15s %-5d %-15s %.2f\n", records[i].name, records[i].age, records[i].city, records[i].salary);
    }
}

// Function to filter records by city
void filter_by_city(Record records[], int count, const char *city) {
    printf("\nRecords from %s:\n", city);
    printf("Name\t\tAge\tCity\t\tSalary\n");
    printf("-----------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        if (strcasecmp(records[i].city, city) == 0) {
            printf("%-15s %-5d %-15s %.2f\n", records[i].name, records[i].age, records[i].city, records[i].salary);
        }
    }
}

// Function to calculate average salary
float average_salary(Record records[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += records[i].salary;
    }
    return (count > 0) ? (total / count) : 0.0;
}

int main() {
    Record records[MAX_RECORDS];
    int record_count;

    const char *filename = "data.csv";  // Ensure there is a file named data.csv in the same directory

    record_count = read_csv(filename, records);
    if (record_count < 0) return 1;

    display_records(records, record_count);

    char city[MAX_NAME_LENGTH];
    printf("\nEnter a city to filter records: ");
    fgets(city, sizeof(city), stdin);
    city[strcspn(city, "\n")] = 0;  // Remove newline character

    filter_by_city(records, record_count, city);
    
    float avg_salary = average_salary(records, record_count);
    printf("\nAverage Salary of all records: %.2f\n", avg_salary);

    return 0;
}