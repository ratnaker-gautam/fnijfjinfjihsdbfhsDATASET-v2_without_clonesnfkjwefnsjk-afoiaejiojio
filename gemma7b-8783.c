//Gemma-7B DATASET v1.0 Category: Table Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SUSPECTS 5
#define MAX_QUESTIONS 10

typedef struct Suspect {
    char name[20];
    int age;
    int location;
    int involvement;
} Suspect;

typedef struct Question {
    char question[100];
    int answer;
} Question;

Suspect suspects[MAX_SUSPECTS] = {
    {"Mr. A", 25, 1, 3},
    {"Ms. B", 30, 2, 2},
    {"Mr. C", 40, 3, 1},
    {"Ms. D", 20, 4, 0},
    {"Mr. E", 35, 5, 0}
};

Question questions[MAX_QUESTIONS] = {
    {"Where was Mr. A at the time of the crime?", 1},
    {"Did Ms. B have a weapon in her hand?", 0},
    {"Was Mr. C seen near the victim's body?", 1},
    {"Did Ms. D hear any suspicious noises?", 0},
    {"Did Mr. E have any motive for committing the crime?", 0},
    {"Did Mr. A have a strong alibi?", 0},
    {"Did Ms. B have a secret relationship with the victim?", 0},
    {"Was Mr. C betrayed by a friend?", 0},
    {"Did Ms. D have a financial motive?", 0},
    {"Did Mr. E have a grudge against the victim?", 0}
};

int main() {
    srand(time(NULL));

    // Shuffle the suspects and questions
    for (int i = 0; i < MAX_SUSPECTS; i++) {
        int r = rand() % MAX_QUESTIONS;
        suspects[i].location = questions[r].answer;
    }

    // Print the suspects and their locations
    for (int i = 0; i < MAX_SUSPECTS; i++) {
        printf("%s is at location %d.\n", suspects[i].name, suspects[i].location);
    }

    return 0;
}