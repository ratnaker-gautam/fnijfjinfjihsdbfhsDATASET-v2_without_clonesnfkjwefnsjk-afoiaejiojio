//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUESTIONS 10

typedef struct Question
{
    char question[256];
    char options[4][256];
    int answer;
} Question;

Question questions[MAX_QUESTIONS] = {
    {"What is the capital of France?", {"Paris", "Rome", "London", "Berlin"}, 1},
    {"Which planet is the largest?", {"Jupiter", "Mars", "Earth", "Saturn"}, 2},
    {"What is the meaning of the word 'entrepreneur'?", {"Someone who sells things", "Someone who owns a business", "Someone who is good at math", "Someone who is creative"}, 3},
    {"Which scientist invented the theory of relativity?", {"Albert Einstein", "Isaac Newton", "Charles Darwin", "William Heisenberg"}, 4},
    {"What is the sound of one hand clapping?", "Silence", "A hum", "A click", "A thump"},
    {"What is the meaning of the word 'entrepreneur'?", {"Someone who sells things", "Someone who owns a business", "Someone who is good at math", "Someone who is creative"}, 3},
    {"Which animal is the largest predator on Earth?", {"Lion", "Tiger", "Bear", "Shark"}, 5},
    {"What is the chemical symbol for gold?", {"Au", "Ag", "Cu", "Zn"}, 6},
    {"Which composer wrote the Symphony No. 9?", {"Ludwig van Beethoven", "Wolfgang Amadeus Mozart", "Franz Schubert", "Beethoven"}, 7},
    {"What is the meaning of the word 'entrepreneur'?", {"Someone who sells things", "Someone who owns a business", "Someone who is good at math", "Someone who is creative"}, 3}
};

int main()
{
    int i, score = 0;

    for (i = 0; i < MAX_QUESTIONS; i++)
    {
        printf("%s\n", questions[i].question);

        printf("a. %s\n", questions[i].options[0]);
        printf("b. %s\n", questions[i].options[1]);
        printf("c. %s\n", questions[i].options[2]);
        printf("d. %s\n", questions[i].options[3]);

        int answer = getchar();

        if (answer == questions[i].answer)
        {
            score++;
        }
    }

    printf("Your score is: %d/%d\n", score, MAX_QUESTIONS);

    return 0;
}