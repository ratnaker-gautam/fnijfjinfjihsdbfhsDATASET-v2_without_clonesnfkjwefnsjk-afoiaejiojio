//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: sophisticated
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  typedef struct {
    char name[20];
    double income;
    double expenses[5];
    double savings[5];
    double debts[5];
  } PersonalFinance;

  void print_personal_finance(PersonalFinance *pf) {
    printf("Name: %s\n", pf->name);
    printf("Income: %.2f\n", pf->income);
    printf("Expenses:\n");
    for (int i = 0; i < 5; i++) {
      printf("\t%s: %.2f\n", pf->expenses[i], pf->expenses[i]);
    }
    printf("Savings:\n");
    for (int i = 0; i < 5; i++) {
      printf("\t%s: %.2f\n", pf->savings[i], pf->savings[i]);
    }
    printf("Debts:\n");
    for (int i = 0; i < 5; i++) {
      printf("\t%s: %.2f\n", pf->debts[i], pf->debts[i]);
    }
  }

  int main() {
    PersonalFinance pf;
    strcpy(pf.name, "John Doe");
    pf.income = 10000;
    pf.expenses[0] = 500;
    pf.expenses[1] = 200;
    pf.expenses[2] = 300;
    pf.expenses[3] = 100;
    pf.expenses[4] = 150;
    pf.savings[0] = 1000;
    pf.savings[1] = 500;
    pf.savings[2] = 200;
    pf.savings[3] = 100;
    pf.savings[4] = 50;
    pf.debts[0] = 500;
    pf.debts[1] = 200;
    pf.debts[2] = 300;
    pf.debts[3] = 100;
    pf.debts[4] = 150;

    print_personal_finance(&pf);

    return 0;
  }