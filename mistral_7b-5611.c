//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 100
#define ELEMENT_SIZE 100

typedef struct {
    char name[50];
    int age;
    char conspiracy[200];
} Person;

void generate_conspiracy(Person *person) {
    int i, j, k;
    char *conspiracy_elements[10] = {"Illuminati", "Reptilians", "Moon Landing Hoax", "9/11 Truth", "JFK Assassination", "Area 51", "Chemtrails", "Flat Earth", "Lizard People", "New World Order"};

    memset(person->conspiracy, '\0', ELEMENT_SIZE);

    srand(time(NULL));

    for (i = 0; i < 5; i++) {
        j = rand() % 10;
        strcat(person->conspiracy, conspiracy_elements[j]);
        strcat(person->conspiracy, " ");

        k = rand() % 3;
        switch (k) {
            case 0:
                strcat(person->conspiracy, "believes that ");
                break;
            case 1:
                strcat(person->conspiracy, "has proof of ");
                break;
            case 2:
                strcat(person->conspiracy, "is hiding the truth about ");
                break;
        }

        strcat(person->conspiracy, conspiracy_elements[j]);
        strcat(person->conspiracy, " and ");

        if (i != 4) {
            strcat(person->conspiracy, "collaborates with ");
            j = rand() % 10;
            strcat(person->conspiracy, conspiracy_elements[j]);
            strcat(person->conspiracy, " to ");

            k = rand() % 2;
            if (k == 0) {
                strcat(person->conspiracy, "manipulate world events");
            } else {
                strcat(person->conspiracy, "conduct secret experiments");
            }

            strcat(person->conspiracy, ".");
            strcat(person->conspiracy, " ");
        }
    }
}

int main() {
    Person people[MAX_ELEMENTS];
    int i;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        generate_conspiracy(&people[i]);
        printf("Person %d:\n", i + 1);
        printf("Name: %s\n", people[i].name);
        printf("Age: %d\n", people[i].age = rand() % 100 + 18);
        printf("Conspiracy: %s\n\n", people[i].conspiracy);
    }

    return 0;
}