//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

typedef struct {
    char name[50];
    float income;
    float expenses;
    float savings;
} Person;

void generateName(Person *p) {
    int i = rand() % 26;
    char vowels[] = {'A', 'E', 'I', 'O', 'U'};
    char consonants[50];
    int j;

    for (j = 0; j < 10; j++) {
        consonants[j] = 'A' + rand() % 26;
    }

    strcpy(p->name, "");
    strcat(p->name, &consonants[rand() % 11]);
    strcat(p->name, "");
    strcat(p->name, &vowels[i]);

    for (j = 0; j < 5; j++) {
        i = rand() % 26;
        strcat(p->name, &consonants[i]);
    }

    strcat(p->name, "");
    strcat(p->name, &vowels[i]);

    for (j = 0; j < 3; j++) {
        i = rand() % 26;
        strcat(p->name, &consonants[i]);
    }

    strcat(p->name, "");
    strcat(p->name, "\0");
}

void setIncome(Person *p, float income) {
    p->income = income;
}

void setExpenses(Person *p, float expenses) {
    p->expenses = expenses;
}

void setSavings(Person *p, float savings) {
    p->savings = savings;
}

void printPerson(Person p) {
    printf("Name: %s\n", p.name);
    printf("Income: %.2f\n", p.income);
    printf("Expenses: %.2f\n", p.expenses);
    printf("Savings: %.2f\n", p.savings);
    printf("------------------------\n");
}

void calculateSavings(Person *p) {
    p->savings = p->income - p->expenses;
}

int main() {
    srand(time(NULL));
    int i;
    Person people[10];

    for (i = 0; i < 10; i++) {
        generateName(&people[i]);
        setIncome(&people[i], (float) rand() / RAND_MAX * 5000.0);
        setExpenses(&people[i], (float) rand() / RAND_MAX * 3000.0);
        calculateSavings(&people[i]);
        printPerson(people[i]);
        sleep(1);
    }

    return 0;
}