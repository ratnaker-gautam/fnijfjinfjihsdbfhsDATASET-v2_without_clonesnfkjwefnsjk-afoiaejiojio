//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

typedef struct {
    char* name;
    int age;
    char* message;
} person_t;

person_t* create_person(const char* name, int age, const char* message) {
    person_t* person = (person_t*)malloc(sizeof(person_t));
    if (!person) {
        printf("Error: Out of memory\n");
        exit(EXIT_FAILURE);
    }
    person->name = strdup(name);
    person->age = age;
    person->message = strdup(message);
    return person;
}

void delete_person(person_t* person) {
    free(person->name);
    free(person->message);
    free(person);
}

void print_person(const person_t* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Message: %s\n", person->message);
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stdin, NULL, _IONBF, 0);

    person_t* person = NULL;

    while (1) {
        printf("Enter your name: ");
        char name[100];
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        person = create_person(name, 0, "");

        printf("Enter your age: ");
        char age_str[10];
        fgets(age_str, sizeof(age_str), stdin);
        age_str[strcspn(age_str, "\n")] = '\0';
        person->age = atoi(age_str);

        printf("Enter your message: ");
        char message[1000];
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        person->message = realloc(person->message, strlen(message) + 1);
        strcpy(person->message, message);

        print_person(person);

        delete_person(person);
        person = NULL;
    }

    return 0;
}