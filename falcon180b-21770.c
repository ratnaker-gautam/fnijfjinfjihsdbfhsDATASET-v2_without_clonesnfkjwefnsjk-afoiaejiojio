//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX 10

typedef struct {
    char name[20];
    int age;
    float height;
    char eye_color[20];
} Person;

void generateRandomPerson(Person *person) {
    strcpy(person->name, "John Doe");
    person->age = rand() % 100;
    person->height = rand() % 100;
    strcpy(person->eye_color, "Blue");
}

int main() {
    srand(time(NULL));

    Person people[MAX];
    int num_people = 0;

    while (num_people < MAX) {
        Person new_person;
        generateRandomPerson(&new_person);

        int found = 0;
        for (int i = 0; i < num_people; i++) {
            if (strcmp(new_person.name, people[i].name) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            people[num_people] = new_person;
            num_people++;
        }
    }

    printf("The %d most attractive people:\n", MAX);
    for (int i = 0; i < MAX; i++) {
        printf("%s is %d years old, %.2f meters tall, and has %s eyes.\n",
               people[i].name, people[i].age, people[i].height, people[i].eye_color);
    }

    return 0;
}