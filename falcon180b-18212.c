//Falcon-180B DATASET v1.0 Category: Database querying ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_NUM_ROWS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

Person people[MAX_NUM_ROWS];
int num_people = 0;

void add_person(char* name, int age) {
    if (num_people >= MAX_NUM_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        return;
    }

    strncpy(people[num_people].name, name, MAX_NAME_LEN);
    people[num_people].age = age;
    num_people++;
}

void print_people() {
    for (int i = 0; i < num_people; i++) {
        printf("%s, %d\n", people[i].name, people[i].age);
    }
}

void query_people_by_age(int age) {
    for (int i = 0; i < num_people; i++) {
        if (people[i].age == age) {
            printf("%s, %d\n", people[i].name, people[i].age);
        }
    }
}

int main() {
    add_person("Alice", 25);
    add_person("Bob", 30);
    add_person("Charlie", 35);
    add_person("David", 40);

    print_people();

    query_people_by_age(30);

    return 0;
}