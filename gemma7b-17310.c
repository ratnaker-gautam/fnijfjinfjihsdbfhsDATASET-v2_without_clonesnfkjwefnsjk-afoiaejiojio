//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RECORDS 1000

typedef struct Record {
  char name[256];
  int age;
  double balance;
} Record;

Record records[MAX_RECORDS];

void initializeRecords() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    records[i].name[0] = '\0';
    records[i].age = 0;
    records[i].balance = 0.0;
  }
}

void addRecord() {
  Record newRecord;
  printf("Enter name: ");
  scanf("%s", newRecord.name);
  printf("Enter age: ");
  scanf("%d", &newRecord.age);
  printf("Enter balance: ");
  scanf("%lf", &newRecord.balance);

  int i = 0;
  while (records[i].name[0] != '\0') {
    i++;
  }
  records[i] = newRecord;
}

void displayRecords() {
  for (int i = 0; records[i].name[0] != '\0'; i++) {
    printf("Name: %s\n", records[i].name);
    printf("Age: %d\n", records[i].age);
    printf("Balance: %.2lf\n", records[i].balance);
    printf("\n");
  }
}

int main() {
  initializeRecords();
  addRecord();
  addRecord();
  displayRecords();

  return 0;
}