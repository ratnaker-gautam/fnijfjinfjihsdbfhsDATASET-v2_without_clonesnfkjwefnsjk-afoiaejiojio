//LLAMA2-13B DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    char name[20];
    int age;
} person_t;

person_t create_person(void) {
    person_t p;
    printf("What is your name? ");
    scanf("%19s", p.name);
    printf("How old are you? ");
    scanf("%d", &p.age);
    return p;
}

void draw_person(person_t p) {
    printf("Hello, my name is %s and I am %d years old.\n", p.name, p.age);
}

int main(void) {
    srand(time(NULL));

    person_t p1 = create_person();
    draw_person(p1);

    person_t p2 = create_person();
    draw_person(p2);

    printf("Let's play a game!\n");

    int choice;
    do {
        printf("Option 1: Ask a question\n");
        printf("Option 2: Guess the other person's age\n");
        printf("Option 3: End the game\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("What is your question? ");
                scanf("%s", p1.name);
                printf("Answer: %s\n", p2.name);
                break;
            case 2:
                int guess = rand() % 100;
                printf("I think the other person is %d years old\n", guess);
                if (guess == p2.age) {
                    printf("You're right! The other person is %d years old\n", p2.age);
                } else {
                    printf("Too high/low! The other person is %d years old\n", p2.age);
                }
                break;
            case 3:
                printf("Game over! Thanks for playing!\n");
                break;
        }
    } while (choice != 3);

    return 0;
}