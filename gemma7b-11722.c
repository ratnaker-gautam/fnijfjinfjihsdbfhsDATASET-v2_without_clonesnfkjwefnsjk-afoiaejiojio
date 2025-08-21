//Gemma-7B DATASET v1.0 Category: Database querying ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_RECORDS 100

typedef struct Record {
  char name[50];
  int age;
  float salary;
} Record;

Record records[MAX_RECORDS];

void insert_record(char *name, int age, float salary)
{
  int i = 0;
  for (; i < MAX_RECORDS && records[i].name[0] != '\0'; i++) {}
  records[i].name[0] = '\0';
  strcpy(records[i].name, name);
  records[i].age = age;
  records[i].salary = salary;
}

int search_records(char *name)
{
  int i = 0;
  for (; records[i].name[0] != '\0'; i++)
  {
    if (strcmp(records[i].name, name) == 0)
    {
      return i;
    }
  }
  return -1;
}

int main()
{
  insert_record("John Doe", 25, 50000);
  insert_record("Jane Doe", 30, 60000);
  insert_record("Jack Doe", 40, 70000);

  int index = search_records("Jane Doe");
  if (index != -1)
  {
    printf("Name: %s\n", records[index].name);
    printf("Age: %d\n", records[index].age);
    printf("Salary: %.2f\n", records[index].salary);
  } else
  {
    printf("Record not found.\n");
  }

  return 0;
}