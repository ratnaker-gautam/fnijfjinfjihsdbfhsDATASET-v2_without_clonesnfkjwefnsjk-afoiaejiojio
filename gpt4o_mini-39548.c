//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

void inputPersonDetails(Person *p) {
    printf("Enter name: ");
    fgets(p->name, MAX_LENGTH, stdin);
    p->name[strcspn(p->name, "\n")] = '\0'; // Remove newline character

    printf("Enter age: ");
    scanf("%d", &p->age);
}

void displayPersonDetails(const Person *p) {
    printf("\nName: %s\n", p->name);
    printf("Age: %d\n", p->age);
}

void saveToFile(const char *filename, Person *people, int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d\n", people[i].name, people[i].age);
    }
    
    fclose(file);
    printf("Data saved to %s\n", filename);
}

void loadFromFile(const char *filename, Person *people, int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    while (fscanf(file, "%99[^,],%d\n", people[*count].name, &people[*count].age) == 2) {
        (*count)++;
    }

    fclose(file);
    printf("%d records loaded from %s\n", *count, filename);
}

void displayMenu() {
    printf("\n1. Input Person Details\n");
    printf("2. Display All Persons\n");
    printf("3. Save to File\n");
    printf("4. Load from File\n");
    printf("5. Exit\n");
}

int main() {
    Person people[MAX_LENGTH];
    int count = 0;
    int choice;
    
    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after choice input
        
        switch (choice) {
            case 1:
                if (count < MAX_LENGTH) {
                    inputPersonDetails(&people[count]);
                    count++;
                } else {
                    printf("Maximum limit reached. Cannot add more persons.\n");
                }
                break;
            case 2:
                if (count == 0) {
                    printf("No records to display.\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        displayPersonDetails(&people[i]);
                    }
                }
                break;
            case 3:
                saveToFile("people.txt", people, count);
                break;
            case 4:
                loadFromFile("people.txt", people, &count);
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}