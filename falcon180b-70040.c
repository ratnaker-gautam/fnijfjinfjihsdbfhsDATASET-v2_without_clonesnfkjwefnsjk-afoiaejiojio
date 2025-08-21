//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_PEOPLE 100
#define MAX_AGE 150
#define MAX_HEALTH 100
#define MAX_SPEED 100

typedef struct {
    char name[30];
    int age;
    int health;
    int speed;
} person;

void add_person(person *people, int num_people, char name[30], int age, int health, int speed) {
    if (num_people >= MAX_PEOPLE) {
        printf("Error: Too many people\n");
        exit(1);
    }
    strcpy(people[num_people].name, name);
    people[num_people].age = age;
    people[num_people].health = health;
    people[num_people].speed = speed;
    num_people++;
}

void print_person(person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Health: %d\n", person.health);
    printf("Speed: %d\n\n", person.speed);
}

void print_people(person people[], int num_people) {
    for (int i = 0; i < num_people; i++) {
        print_person(people[i]);
    }
}

int main() {
    person people[MAX_PEOPLE];
    int num_people = 0;

    add_person(people, num_people, "John", 25, 90, 60);
    add_person(people, num_people, "Jane", 30, 80, 50);
    add_person(people, num_people, "Bob", 40, 70, 40);

    print_people(people, num_people);

    return 0;
}