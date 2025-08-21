//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: complete
#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 10

typedef struct Record {
  char name[20];
  int account_no;
  double balance;
} Record;

Record records[MAX_RECORDS];

void add_record(char *name, int account_no, double balance) {
  int i = 0;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (records[i].account_no == 0) {
      strcpy(records[i].name, name);
      records[i].account_no = account_no;
      records[i].balance = balance;
      return;
    }
  }

  printf("Error: Record limit reached.\n");
}

void search_record(int account_no) {
  int i = 0;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (records[i].account_no == account_no) {
      printf("Name: %s\n", records[i].name);
      printf("Account No: %d\n", records[i].account_no);
      printf("Balance: %.2lf\n", records[i].balance);
      return;
    }
  }

  printf("Error: Record not found.\n");
}

void update_record(int account_no, double new_balance) {
  int i = 0;
  for (i = 0; i < MAX_RECORDS; i++) {
    if (records[i].account_no == account_no) {
      records[i].balance = new_balance;
      return;
    }
  }

  printf("Error: Record not found.\n");
}

int main() {
  add_record("John Doe", 1234, 1000.0);
  add_record("Jane Doe", 5678, 2000.0);
  add_record("Peter Pan", 9841, 3000.0);

  search_record(1234);
  update_record(5678, 2500.0);

  search_record(5678);

  return 0;
}