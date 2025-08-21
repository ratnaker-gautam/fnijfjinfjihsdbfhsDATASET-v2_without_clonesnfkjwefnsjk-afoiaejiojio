//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_PEOPLE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
} Person;

typedef struct {
    Person *people;
    int count;
    int capacity;
} Database;

// Function prototypes
Database* create_database(int capacity);
void free_database(Database *db);
int add_person(Database *db, const char *name, int age, float height);
void print_database(const Database *db);
void sort_database(Database *db);
void swap(Person *a, Person *b);
void resize_database(Database *db);

int main() {
    Database *db = create_database(2);
    
    // Adding people to the database
    add_person(db, "Alice", 30, 5.5);
    add_person(db, "Bob", 25, 5.9);
    add_person(db, "Charlie", 28, 5.8);
    add_person(db, "Diana", 35, 5.4);
    
    printf("Database before sorting:\n");
    print_database(db);
    
    sort_database(db);
    
    printf("\nDatabase after sorting by age:\n");
    print_database(db);
    
    // Free the allocated memory for the database
    free_database(db);
    return 0;
}

Database* create_database(int capacity) {
    Database *db = (Database *)malloc(sizeof(Database));
    if (db == NULL) {
        perror("Failed to create database");
        exit(EXIT_FAILURE);
    }
    db->capacity = capacity;
    db->count = 0;
    db->people = (Person *)malloc(capacity * sizeof(Person));
    if (db->people == NULL) {
        free(db);
        perror("Failed to allocate memory for people");
        exit(EXIT_FAILURE);
    }
    return db;
}

void free_database(Database *db) {
    if (db == NULL) return;
    free(db->people);
    free(db);
}

int add_person(Database *db, const char *name, int age, float height) {
    if (db->count >= db->capacity) {
        resize_database(db);
    }
    
    strncpy(db->people[db->count].name, name, MAX_NAME_LENGTH);
    db->people[db->count].name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    db->people[db->count].age = age;
    db->people[db->count].height = height;
    db->count++;
    return db->count - 1; // Return the index of the added person
}

void print_database(const Database *db) {
    for (int i = 0; i < db->count; i++) {
        printf("Person %d: Name: %s, Age: %d, Height: %.2f\n", 
                i + 1, db->people[i].name, db->people[i].age, db->people[i].height);
    }
}

void sort_database(Database *db) {
    for (int i = 0; i < db->count - 1; i++) {
        for (int j = 0; j < db->count - 1 - i; j++) {
            if (db->people[j].age > db->people[j + 1].age) {
                swap(&db->people[j], &db->people[j + 1]);
            }
        }
    }
}

void swap(Person *a, Person *b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

void resize_database(Database *db) {
    db->capacity *= 2;
    db->people = (Person *)realloc(db->people, db->capacity * sizeof(Person));
    if (db->people == NULL) {
        perror("Failed to resize database");
        free_database(db);
        exit(EXIT_FAILURE);
    }
}