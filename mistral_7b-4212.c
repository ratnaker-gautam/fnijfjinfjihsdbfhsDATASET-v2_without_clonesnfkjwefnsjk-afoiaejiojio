//MISTRAL-7B DATASET v1.0 Category: Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_CHAR 256
#define MAX_LINES 100
#define MAX_COLUMNS 80

typedef struct {
    char name[MAX_CHAR];
    int age;
    float height;
} Person;

void generate_name(char *name) {
    int i;
    char vowels[] = {'A', 'E', 'I', 'O', 'U'};
    char consonants[] = {'B', 'C', 'D', 'F', 'G', 'H', 'J', 'K', 'L', 'M', 'N', 'P', 'Q', 'R', 'S', 'T', 'V', 'W', 'X', 'Y', 'Z'};

    name[0] = vowels[rand() % 5];

    for (i = 1; i < 10; i++) {
        name[i] = (i % 2 == 0) ? consonants[rand() % 21] : vowels[rand() % 5];
    }
}

Person create_person() {
    Person person;
    generate_name(person.name);
    person.age = rand() % 100 + 1;
    person.height = (float) rand() / RAND_MAX * 2.0;
    return person;
}

void print_person(Person person) {
    printf("------------------------------------\n");
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %.2f\n", person.height);
    printf("------------------------------------\n");
}

int main() {
    srand(time(NULL));
    Person people[MAX_LINES];

    for (int i = 0; i < MAX_LINES; i++) {
        print_person(create_person());
    }

    return 0;
}