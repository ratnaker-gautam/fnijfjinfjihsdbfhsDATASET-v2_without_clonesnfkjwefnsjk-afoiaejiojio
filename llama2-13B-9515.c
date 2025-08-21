//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define MAX_ARRAY_SIZE 100

typedef struct {
    char name[MAX_STR_LEN];
    int age;
} person;

void print_name_and_age(person *person);
void get_name_and_age(person *person);

int main() {
    person persons[MAX_ARRAY_SIZE];
    int i;

    // Initialize array with random values
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        persons[i].name[0] = 'A' + (rand() % 26);
        persons[i].age = (rand() % 100) + 1;
    }

    // Print names and ages in a fancy style
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        print_name_and_age(persons + i);
        printf("\n");
    }

    return 0;
}

void print_name_and_age(person *person) {
    int len = strlen(person->name);
    for (int j = 0; j < len; j++) {
        if (isalpha(person->name[j])) {
            printf("%c", person->name[j] + 'A' - 'a');
        } else {
            printf("%c", person->name[j]);
        }
    }
    printf(" is %d years old\n", person->age);
}

void get_name_and_age(person *person) {
    printf("Enter name: ");
    scanf("%s", person->name);
    printf("Enter age: ");
    scanf("%d", &person->age);
}