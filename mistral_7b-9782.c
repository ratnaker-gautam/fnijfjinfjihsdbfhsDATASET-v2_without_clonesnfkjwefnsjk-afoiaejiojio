//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MIN_YEAR 1900
#define MAX_YEAR 2022

typedef struct {
    char name[MAX_NAME_LENGTH];
    int birth_year;
} Person;

void generate_lucky_number(Person *person) {
    int name_sum = 0;
    int birth_year_sum = 0;

    // Calculate name sum
    int name_length = strlen(person->name);
    for (int i = 0; i < name_length; i++) {
        name_sum += (int)toupper((unsigned char)person->name[i]);
    }

    // Calculate birth year sum
    birth_year_sum = person->birth_year;

    // Calculate lucky number
    int lucky_number = sqrt(pow(name_sum, 2) + pow(birth_year_sum, 2));

    printf("Your lucky number is: %d\n", lucky_number);
}

int main(int argc, char *argv[]) {
    Person person;

    if (argc != 3) {
        printf("Usage: %s <name> <birth_year>\n", argv[0]);
        return 1;
    }

    strcpy(person.name, argv[1]);
    person.birth_year = atoi(argv[2]);

    // Check validity of name and birth year
    if (strlen(person.name) > MAX_NAME_LENGTH || person.birth_year < MIN_YEAR || person.birth_year > MAX_YEAR) {
        printf("Invalid input. Name should be maximum %d characters long and birth year should be between %d and %d.\n", MAX_NAME_LENGTH, MIN_YEAR, MAX_YEAR);
        return 1;
    }

    // Generate lucky number
    generate_lucky_number(&person);

    return 0;
}