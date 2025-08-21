//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ANSWERS 5

typedef struct {
    char name[20];
    int age;
    char occupation[20];
    int lucky_number;
} Person;

int main() {
    time_t t;
    srand(time(NULL));

    // Create an array of 5 people
    Person people[NUM_ANSWERS] = {
        {"John Doe", 25, "Software Engineer", 13},
        {"Jane Doe", 30, "Teacher", 7},
        {"Jack Doe", 40, "Lawyer", 22},
        {"Mary Doe", 50, "Nurse", 18},
        {"Bob Doe", 60, "Retired", 3}
    };

    // Get a random person
    int index = rand() % NUM_ANSWERS;

    // Print the person's name, age, occupation, and lucky number
    printf("Your fortune teller has revealed the following information:\n");
    printf("Name: %s\n", people[index].name);
    printf("Age: %d\n", people[index].age);
    printf("Occupation: %s\n", people[index].occupation);
    printf("Lucky Number: %d\n", people[index].lucky_number);

    // Give a fortune
    switch (rand() % 3) {
        case 0:
            printf("You will have a prosperous future.");
            break;
        case 1:
            printf("You will experience great happiness.");
            break;
        case 2:
            printf("You will overcome all obstacles.");
            break;
    }

    return 0;
}