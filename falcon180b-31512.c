//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_PERSON 3
#define MAX_PHONE_NUMBER_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_phone_numbers;
    char phone_numbers[MAX_NUMBERS_PER_PERSON][MAX_PHONE_NUMBER_LENGTH];
} Person;

void add_phone_number(Person *person) {
    int i;
    char input_buffer[MAX_PHONE_NUMBER_LENGTH];

    printf("Enter a phone number for %s: ", person->name);
    fgets(input_buffer, MAX_PHONE_NUMBER_LENGTH, stdin);
    input_buffer[strcspn(input_buffer, "\n")] = '\0';

    for (i = 0; i < person->num_phone_numbers; i++) {
        if (strcmp(input_buffer, person->phone_numbers[i]) == 0) {
            printf("Phone number already exists.\n");
            return;
        }
    }

    strcpy(person->phone_numbers[person->num_phone_numbers], input_buffer);
    person->num_phone_numbers++;
}

void display_person(Person *person) {
    int i;

    printf("Name: %s\n", person->name);
    printf("Phone numbers:\n");

    for (i = 0; i < person->num_phone_numbers; i++) {
        printf("  %s\n", person->phone_numbers[i]);
    }
}

int main() {
    Person romeo, juliet;

    strcpy(romeo.name, "Romeo");
    strcpy(juliet.name, "Juliet");

    add_phone_number(&romeo);
    add_phone_number(&romeo);
    add_phone_number(&romeo);
    add_phone_number(&juliet);
    add_phone_number(&juliet);

    display_person(&romeo);
    display_person(&juliet);

    return 0;
}