//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: scientific
#include <stdio.h>
#include <string.h>

struct Person {
    char name[50];
    int age;
    float income;
};

void display_person(struct Person p) {
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Income: %.2f\n", p.income);
}

struct Person add_person(struct Person p1, struct Person p2) {
    strcpy(p1.name, p2.name);
    p1.age += p2.age;
    p1.income += p2.income;
    return p1;
}

void save_money(struct Person *p, float amount) {
    p->income -= amount;
    printf("%s has saved %.2f\n", p->name, amount);
}

void retire(struct Person *p, int years) {
    p->age += years;
    p->income = 0.0;
    printf("%s has retired and has no income.\n", p->name);
}

int main() {
    struct Person person1 = {"John Doe", 30, 5000.0};
    struct Person person2 = {"Jane Doe", 35, 6000.0};

    display_person(person1);
    printf("\n");

    struct Person merged_person = add_person(person1, person2);
    display_person(merged_person);
    printf("\n");

    save_money(&merged_person, 1000.0);
    display_person(merged_person);
    printf("\n");

    retire(&merged_person, 60);
    display_person(merged_person);

    return 0;
}