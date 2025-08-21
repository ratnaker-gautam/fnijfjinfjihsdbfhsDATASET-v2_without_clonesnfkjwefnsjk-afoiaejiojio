//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUM_ROWS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char address[MAX_NAME_LENGTH];
} Record;

void createTable(Record* table) {
    int i;
    for (i = 0; i < MAX_NUM_ROWS; i++) {
        strcpy(table[i].name, "");
        table[i].age = 0;
        strcpy(table[i].address, "");
    }
}

void addRecord(Record* table) {
    int numRows = 0;
    char name[MAX_NAME_LENGTH];
    int age;
    char address[MAX_NAME_LENGTH];

    printf("Enter name: ");
    scanf("%s", name);
    printf("Enter age: ");
    scanf("%d", &age);
    printf("Enter address: ");
    scanf("%s", address);

    if (numRows >= MAX_NUM_ROWS) {
        printf("Table is full.\n");
        return;
    }

    strcpy(table[numRows].name, name);
    table[numRows].age = age;
    strcpy(table[numRows].address, address);
    numRows++;
}

void displayTable(Record* table) {
    int i;
    for (i = 0; i < MAX_NUM_ROWS; i++) {
        if (strlen(table[i].name) > 0) {
            printf("Name: %s\n", table[i].name);
            printf("Age: %d\n", table[i].age);
            printf("Address: %s\n", table[i].address);
            printf("\n");
        }
    }
}

int main() {
    Record table[MAX_NUM_ROWS];
    createTable(table);

    int choice;
    while (1) {
        printf("1. Add record\n");
        printf("2. Display table\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addRecord(table);
            break;
        case 2:
            displayTable(table);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}