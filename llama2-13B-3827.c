//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} person_t;

void greet(person_t *person) {
    printf("Hello, my name is %s and I am %d years old.\n", person->name, person->age);
}

int main() {
    person_t person = {
        .name = "Alice",
        .age = 25
    };

    srand(time(NULL));

    printf("Let's play a game of guessing ages! \n");

    do {
        int guess = rand() % MAX_AGE + 1;

        if (guess == person.age) {
            printf("You guessed my age correctly! The answer is %d\n", person.age);
        } else if (guess < person.age) {
            printf("You underestimated my age. The answer is %d\n", person.age);
        } else {
            printf("You overestimated my age. The answer is %d\n", person.age);
        }

        printf("Want to play again? (y/n): ");
        char response = getchar();

        if (response == 'y' || response == 'Y') {
            continue;
        } else {
            break;
        }
    } while (1);

    return 0;
}