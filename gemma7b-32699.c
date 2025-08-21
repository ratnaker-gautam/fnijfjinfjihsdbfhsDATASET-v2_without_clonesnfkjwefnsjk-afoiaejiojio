//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define REC_LEN 20

typedef struct Record {
  char name[REC_LEN];
  int account_no;
  double balance;
} Record;

Record records[MAX_RECORDS];

void init_records() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    records[i].name[0] = '\0';
    records[i].account_no = 0;
    records[i].balance = 0.0;
  }
}

int find_record(char *name) {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (strcmp(records[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

void deposit(char *name, double amount) {
  int rec_idx = find_record(name);
  if (rec_idx != -1) {
    records[rec_idx].balance += amount;
  } else {
    printf("Error: Record not found.\n");
  }
}

void withdraw(char *name, double amount) {
  int rec_idx = find_record(name);
  if (rec_idx != -1) {
    double bal = records[rec_idx].balance;
    if (amount <= bal) {
      records[rec_idx].balance -= amount;
    } else {
      printf("Error: Insufficient funds.\n");
    }
  } else {
    printf("Error: Record not found.\n");
  }
}

void print_records() {
  for (int i = 0; i < MAX_RECORDS; i++) {
    if (records[i].name[0] != '\0') {
      printf("Name: %s, Account No: %d, Balance: %.2lf\n", records[i].name, records[i].account_no, records[i].balance);
    }
  }
}

int main() {
  init_records();

  deposit("John Doe", 100.0);
  deposit("Jane Doe", 200.0);
  withdraw("John Doe", 50.0);
  withdraw("Jane Doe", 100.0);

  print_records();

  return 0;
}