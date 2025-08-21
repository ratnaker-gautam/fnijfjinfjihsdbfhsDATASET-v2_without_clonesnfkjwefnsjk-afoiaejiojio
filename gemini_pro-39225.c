//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
    char occupation[MAX_NAME_LEN];
    int health;
    int hunger;
    int thirst;
} Survivor;

typedef struct {
    Survivor survivors[MAX_ROWS];
    int num_rows;
} Database;

Database database;

void init_database() {
    database.num_rows = 0;
}

void add_survivor(char *name, int age, char gender, char *occupation, int health, int hunger, int thirst) {
    if (database.num_rows >= MAX_ROWS) {
        printf("Database is full!\n");
        return;
    }

    strcpy(database.survivors[database.num_rows].name, name);
    database.survivors[database.num_rows].age = age;
    database.survivors[database.num_rows].gender = gender;
    strcpy(database.survivors[database.num_rows].occupation, occupation);
    database.survivors[database.num_rows].health = health;
    database.survivors[database.num_rows].hunger = hunger;
    database.survivors[database.num_rows].thirst = thirst;

    database.num_rows++;
}

void print_database() {
    for (int i = 0; i < database.num_rows; i++) {
        printf("%s, %d, %c, %s, %d, %d, %d\n", 
            database.survivors[i].name, 
            database.survivors[i].age, 
            database.survivors[i].gender, 
            database.survivors[i].occupation, 
            database.survivors[i].health, 
            database.survivors[i].hunger, 
            database.survivors[i].thirst);
    }
}

int main() {
    init_database();

    add_survivor("John Doe", 30, 'M', "Doctor", 100, 50, 50);
    add_survivor("Jane Doe", 25, 'F', "Nurse", 75, 75, 75);
    add_survivor("Bob Smith", 40, 'M', "Soldier", 100, 100, 100);
    add_survivor("Alice Smith", 35, 'F', "Teacher", 75, 75, 75);

    print_database();

    return 0;
}