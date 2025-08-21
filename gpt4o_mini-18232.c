//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define NAME_LEN 50
#define CITY_LEN 50

typedef struct {
    char name[NAME_LEN];
    int age;
    char city[CITY_LEN];
} Person;

// Function prototypes
void addPerson(Person *people, int *count);
void displayPeople(Person *people, int count);
void saveToFile(Person *people, int count, const char *filename);
int loadFromFile(Person *people, const char *filename);
void filterByCity(Person *people, int count, const char *city);

int main() {
    Person people[MAX_RECORDS];
    int count = 0;
    int choice;
    const char *filename = "people_data.txt";

    // Load existing data
    count = loadFromFile(people, filename);
    if (count == -1) {
        printf("Error loading data from file.\n");
        return 1;
    }

    do {
        printf("\nData Mining Example Program\n");
        printf("1. Add Person\n");
        printf("2. Display People\n");
        printf("3. Filter by City\n");
        printf("4. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline

        switch (choice) {
            case 1:
                addPerson(people, &count);
                break;
            case 2:
                displayPeople(people, count);
                break;
            case 3: {
                char city[CITY_LEN];
                printf("Enter city to filter: ");
                fgets(city, CITY_LEN, stdin);
                strtok(city, "\n"); // remove newline
                filterByCity(people, count, city);
                break;
            }
            case 4:
                saveToFile(people, count, filename);
                printf("Data saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addPerson(Person *people, int *count) {
    if (*count >= MAX_RECORDS) {
        printf("Cannot add more records. Maximum reached.\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(people[*count].name, NAME_LEN, stdin);
    strtok(people[*count].name, "\n"); // remove newline

    printf("Enter age: ");
    scanf("%d", &people[*count].age);
    getchar(); // to consume newline

    printf("Enter city: ");
    fgets(people[*count].city, CITY_LEN, stdin);
    strtok(people[*count].city, "\n"); // remove newline

    (*count)++;
    printf("Person added successfully!\n");
}

void displayPeople(Person *people, int count) {
    if (count == 0) {
        printf("No records available.\n");
        return;
    }
    
    printf("\nList of People:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d, City: %s\n", people[i].name, people[i].age, people[i].city);
    }
}

void saveToFile(Person *people, int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d,%s\n", people[i].name, people[i].age, people[i].city);
    }

    fclose(file);
}

int loadFromFile(Person *people, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // No records yet
    }

    int count = 0;
    while (fscanf(file, "%49[^,],%d,%49[^\n]\n", people[count].name, &people[count].age, people[count].city) == 3) {
        count++;
        if (count >= MAX_RECORDS)
            break;
    }

    fclose(file);
    return count;
}

void filterByCity(Person *people, int count, const char *city) {
    printf("\nPeople from %s:\n", city);
    int found = 0;
    
    for (int i = 0; i < count; i++) {
        if (strcmp(people[i].city, city) == 0) {
            printf("Name: %s, Age: %d\n", people[i].name, people[i].age);
            found = 1;
        }
    }

    if (!found) {
        printf("No records found for city %s.\n", city);
    }
}