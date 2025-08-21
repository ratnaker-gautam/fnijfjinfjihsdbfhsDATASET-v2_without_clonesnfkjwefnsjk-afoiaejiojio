//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
} Person;

typedef struct {
    int rows;
    int cols;
    Person data[MAX_ROWS][MAX_COLS];
} Database;

void init_database(Database *db) {
    db->rows = 0;
    db->cols = 0;
    memset(db->data, 0, sizeof(Person) * MAX_ROWS * MAX_COLS);
}

int get_free_row(Database *db) {
    for (int i = 0; i < MAX_ROWS; i++) {
        if (db->data[i][0].name[0] == '\0') {
            return i;
        }
    }
    return -1;
}

int get_free_col(Database *db) {
    return db->cols;
}

void set_name(Person *p, char *name) {
    strncpy(p->name, name, MAX_NAME_LEN);
}

void set_age(Person *p, int age) {
    p->age = age;
}

void set_gender(Person *p, char gender) {
    p->gender = gender;
}

char *get_name(Person *p) {
    return p->name;
}

int get_age(Person *p) {
    return p->age;
}

char get_gender(Person *p) {
    return p->gender;
}

void print_person(Person *p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Gender: %c\n", p->gender);
}

void print_database(Database *db) {
    for (int i = 0; i < db->rows; i++) {
        for (int j = 0; j < db->cols; j++) {
            print_person(&db->data[i][j]);
        }
    }
}

int main() {
    Database db;
    init_database(&db);

    int choice;
    do {
        printf("1. Add person\n");
        printf("2. Delete person\n");
        printf("3. Print database\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add person
                break;
            case 2:
                // Delete person
                break;
            case 3:
                print_database(&db);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}