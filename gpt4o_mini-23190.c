//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 100
#define MAX_CITY_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char city[MAX_CITY_LENGTH];
} Person;

// Function prototypes
void loadData(const char *filename, Person people[], int *count);
void displayData(const Person people[], int count);
void findByCity(const Person people[], int count, const char *city);
void findByAgeRange(const Person people[], int count, int minAge, int maxAge);

int main() {
    Person people[MAX_RECORDS];
    int count = 0;
    
    // Load data from the CSV file
    loadData("data.csv", people, &count);
    
    // Display loaded data
    printf("Loaded Data:\n");
    displayData(people, count);
    
    // Find by city
    char city[MAX_CITY_LENGTH];
    printf("\nEnter city to find: ");
    scanf("%s", city);
    printf("People in %s:\n", city);
    findByCity(people, count, city);
    
    // Find by age range
    int minAge, maxAge;
    printf("\nEnter minimum age: ");
    scanf("%d", &minAge);
    printf("Enter maximum age: ");
    scanf("%d", &maxAge);
    printf("People aged between %d and %d:\n", minAge, maxAge);
    findByAgeRange(people, count, minAge, maxAge);
    
    return 0;
}

void loadData(const char *filename, Person people[], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Unable to open the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Skip header line
    char buffer[256];
    fgets(buffer, sizeof(buffer), file);
    
    // Read data from the file
    while (fscanf(file, "%99[^,],%d,%99[^\n]\n",
                  people[*count].name,
                  &people[*count].age,
                  people[*count].city) == 3) {
        (*count)++;
        if (*count >= MAX_RECORDS) break;
    }

    fclose(file);
}

void displayData(const Person people[], int count) {
    printf("%-20s %-5s %-20s\n", "Name", "Age", "City");
    printf("----------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-5d %-20s\n", people[i].name, people[i].age, people[i].city);
    }
}

void findByCity(const Person people[], int count, const char *city) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(people[i].city, city) == 0) {
            printf("%-20s %-5d %-20s\n", people[i].name, people[i].age, people[i].city);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found in %s\n", city);
    }
}

void findByAgeRange(const Person people[], int count, int minAge, int maxAge) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (people[i].age >= minAge && people[i].age <= maxAge) {
            printf("%-20s %-5d %-20s\n", people[i].name, people[i].age, people[i].city);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found in the age range [%d, %d]\n", minAge, maxAge);
    }
}