//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Record;

void createDatabase(Record database[MAX_RECORDS]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        strcpy(database[i].name, "");
        database[i].age = 0;
    }
}

int addRecord(Record database[MAX_RECORDS], char name[MAX_NAME_LENGTH], int age) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, "") == 0) {
            strcpy(database[i].name, name);
            database[i].age = age;
            return 1;
        }
    }
    return 0;
}

int searchRecord(Record database[MAX_RECORDS], char name[MAX_NAME_LENGTH]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Record found:\nName: %s\nAge: %d\n", database[i].name, database[i].age);
            return 1;
        }
    }
    printf("Record not found.\n");
    return 0;
}

int main() {
    Record database[MAX_RECORDS];
    createDatabase(database);

    char name[MAX_NAME_LENGTH];
    int age;

    while (1) {
        printf("Enter name (max %d characters): ", MAX_NAME_LENGTH - 1);
        scanf("%s", name);

        printf("Enter age (max %d): ", MAX_AGE);
        scanf("%d", &age);

        if (addRecord(database, name, age)) {
            printf("Record added.\n");
        } else {
            printf("Database is full.\n");
        }

        char choice;
        printf("Press's' to search for a record, or any other key to continue adding records:\n");
        scanf(" %c", &choice);

        if (choice =='s' || choice == 'S') {
            printf("Enter name to search for:\n");
            scanf("%s", name);

            if (searchRecord(database, name)) {
                printf("\n");
            }
        }
    }

    return 0;
}