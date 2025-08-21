//LLAMA2-13B DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 256
#define MAX_AGE 100
#define MAX_COUNTRY_LEN 32

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char country[MAX_COUNTRY_LEN];
} person_t;

void init_person(person_t* p) {
    p->age = 0;
    p->name[0] = '\0';
    p->country[0] = '\0';
}

void print_person(person_t* p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Country: %s\n", p->country);
}

void set_name(person_t* p, char* name) {
    strcpy(p->name, name);
}

void set_age(person_t* p, int age) {
    p->age = age;
}

void set_country(person_t* p, char* country) {
    strcpy(p->country, country);
}

int main() {
    srand(time(NULL));

    person_t person;
    init_person(&person);

    char name[] = "John";
    set_name(&person, name);

    int age = rand() % 100 + 1;
    set_age(&person, age);

    char country[] = "USA";
    set_country(&person, country);

    print_person(&person);

    return 0;
}