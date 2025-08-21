//Falcon-180B DATASET v1.0 Category: Sorting ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
} Person;

int compare_by_name(const void *a, const void *b) {
    Person *p1 = (Person *)a;
    Person *p2 = (Person *)b;
    return strcmp(p1->name, p2->name);
}

int compare_by_age(const void *a, const void *b) {
    Person *p1 = (Person *)a;
    Person *p2 = (Person *)b;
    if (p1->age > p2->age) {
        return 1;
    } else if (p1->age < p2->age) {
        return -1;
    } else {
        return 0;
    }
}

void print_people(Person *people, int n) {
    for (int i = 0; i < n; i++) {
        printf("%s %d\n", people[i].name, people[i].age);
    }
}

int main() {
    Person people[] = {{"Alice", 25}, {"Bob", 30}, {"Charlie", 20}, {"David", 35}};
    int n = sizeof(people) / sizeof(Person);

    printf("Before sorting:\n");
    print_people(people, n);

    qsort(people, n, sizeof(Person), compare_by_age);

    printf("\nAfter sorting by age:\n");
    print_people(people, n);

    qsort(people, n, sizeof(Person), compare_by_name);

    printf("\nAfter sorting by name:\n");
    print_people(people, n);

    return 0;
}