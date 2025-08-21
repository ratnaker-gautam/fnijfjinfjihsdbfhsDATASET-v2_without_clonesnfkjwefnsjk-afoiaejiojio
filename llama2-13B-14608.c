//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define database structure
typedef struct {
    char name[50];
    int age;
} person;

// Define database
person db[10] = {
    {"Alice", 25},
    {"Bob", 30},
    {"Charlie", 35},
    {"David", 20},
    {"Eve", 28},
    {"Frank", 40},
    {"Grace", 32},
    {"Helen", 22},
    {"Ivan", 45},
    {"Jane", 29}
};

// Define function to add new person to database
void add_person(char *name, int age) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(db[i].name, name) != 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Database is full, cannot add new person\n");
        return;
    }
    strcpy(db[i].name, name);
    db[i].age = age;
}

// Define function to retrieve all persons in database
void print_all_persons() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d. %s (%d)\n", i + 1, db[i].name, db[i].age);
    }
}

// Define function to retrieve a specific person from database
void print_person(char *name) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(db[i].name, name) == 0) {
            printf("%d. %s (%d)\n", i + 1, db[i].name, db[i].age);
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    // Add some random persons to the database
    for (int i = 0; i < 5; i++) {
        char name[50];
        int age;
        do {
            printf("Please enter name: ");
            fgets(name, 50, stdin);
            age = rand() % 50 + 1;
        } while (strlen(name) == 0 || age < 1 || age > 100);
        add_person(name, age);
    }

    // Print all persons in the database
    print_all_persons();

    // Print a specific person from the database
    char name[] = "Alice";
    print_person(name);

    return 0;
}