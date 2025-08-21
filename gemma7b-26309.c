//Gemma-7B DATASET v1.0 Category: Database querying ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10

typedef struct Record
{
    char name[20];
    int age;
    double salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(char* name, int age, double salary)
{
    int i = 0;
    for (; i < MAX_RECORDS && records[i].name[0] != '\0'; i++) {}

    records[i].name[0] = '\0';
    strcpy(records[i].name, name);
    records[i].age = age;
    records[i].salary = salary;
}

void queryRecords(char* name)
{
    int i = 0;
    for (; records[i].name[0] != '\0'; i++)
    {
        if (strcmp(records[i].name, name) == 0)
        {
            printf("Name: %s\n", records[i].name);
            printf("Age: %d\n", records[i].age);
            printf("Salary: %.2lf\n", records[i].salary);
        }
    }
}

int main()
{
    insertRecord("John Doe", 25, 50000);
    insertRecord("Jane Doe", 30, 60000);
    insertRecord("Jack Doe", 40, 70000);

    queryRecords("Jane Doe");

    return 0;
}