//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: imaginative
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct{
  int acc_no;
  char name[50];
  float bal;
}bank_record;

void open_acc(bank_record *acc, int acc_no, char name[], float bal){
  acc->acc_no = acc_no;
  strcpy(acc->name, name);
  acc->bal = bal;
}

void close_acc(bank_record *acc){
  printf("Account Closed!\n");
}

void transfer(bank_record *acc1, bank_record *acc2, float amt){
  if(acc1->bal >= amt){
    acc1->bal -= amt;
    acc2->bal += amt;
    printf("Amount transferred!\n");
  }
  else{
    printf("Insufficient Balance!\n");
  }
}

void display(bank_record *acc){
  printf("Account No: %d\n", acc->acc_no);
  printf("Name: %s\n", acc->name);
  printf("Balance: %.2f\n", acc->bal);
}

int main(){
  bank_record acc1, acc2;
  open_acc(&acc1, 1, "John", 1000.00);
  open_acc(&acc2, 2, "Mary", 2000.00);

  printf("Acc1 Balance: %.2f\n", acc1.bal);
  printf("Acc2 Balance: %.2f\n", acc2.bal);

  transfer(&acc1, &acc2, 500.00);
  printf("Acc1 Balance: %.2f\n", acc1.bal);
  printf("Acc2 Balance: %.2f\n", acc2.bal);

  close_acc(&acc1);
  close_acc(&acc2);

  return 0;
}