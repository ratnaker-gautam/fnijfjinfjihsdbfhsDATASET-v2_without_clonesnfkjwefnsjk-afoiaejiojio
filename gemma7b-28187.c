//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100

typedef struct Record
{
    char name[20];
    int age;
    float salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(char *name, int age, float salary)
{
    int i = 0;
    for (; i < MAX_RECORDS && records[i].name[0] != '\0'; i++) {}
    records[i].name[0] = '\0';
    strcpy(records[i].name, name);
    records[i].age = age;
    records[i].salary = salary;
}

void searchRecord(char *name)
{
    int i = 0;
    for (; i < MAX_RECORDS && records[i].name[0] != '\0'; i++)
    {
        if (strcmp(records[i].name, name) == 0)
        {
            printf("Name: %s\n", records[i].name);
            printf("Age: %d\n", records[i].age);
            printf("Salary: %.2f\n", records[i].salary);
            return;
        }
    }
    printf("Record not found.\n");
}

int main()
{
    insertRecord("John Doe", 25, 50000);
    insertRecord("Jane Doe", 30, 60000);
    insertRecord("Peter Pan", 12, 30000);

    searchRecord("Jane Doe");

    return 0;
}