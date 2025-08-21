//Falcon-180B DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[50];
    int age;
    float height;
    float weight;
} Person;

Person people[MAX_ROWS];
int num_people = 0;

void add_person(char* name, int age, float height, float weight) {
    if (num_people >= MAX_ROWS) {
        printf("Error: Maximum number of people reached.\n");
        return;
    }
    strcpy(people[num_people].name, name);
    people[num_people].age = age;
    people[num_people].height = height;
    people[num_people].weight = weight;
    num_people++;
}

void query_people(int (*compare)(const void*, const void*)) {
    qsort(people, num_people, sizeof(Person), compare);
    for (int i = 0; i < num_people; i++) {
        printf("%s\t%d\t%.2f\t%.2f\n", people[i].name, people[i].age, people[i].height, people[i].weight);
    }
}

int compare_age(const void* a, const void* b) {
    return ((Person*)a)->age - ((Person*)b)->age;
}

int compare_height(const void* a, const void* b) {
    return ((Person*)a)->height - ((Person*)b)->height;
}

int compare_weight(const void* a, const void* b) {
    return ((Person*)a)->weight - ((Person*)b)->weight;
}

int main() {
    add_person("Alice", 25, 165.5, 60.0);
    add_person("Bob", 30, 180.0, 80.0);
    add_person("Charlie", 20, 170.5, 70.0);
    add_person("David", 35, 190.0, 95.0);

    query_people(compare_age);
    printf("\n");

    query_people(compare_height);
    printf("\n");

    query_people(compare_weight);
    printf("\n");

    return 0;
}