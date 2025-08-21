//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct Question
{
    char question[256];
    char answers[MAX_ANSWERS][256];
    int correctAnswer;
} Question;

void generateQuestions()
{
    // Create an array of questions
    Question questions[MAX_QUESTIONS] = {
        {"What is the meaning of the word 'entrepreneur'?", {"A. A person who owns and operates a business", "B. A person who is good at math", "C. A person who is creative", "D. A person who is ambitious"}, 1},
        {"Which scientist invented the theory of relativity?", {"A. Albert Einstein", "B. Isaac Newton", "C. Charles Darwin", "D. Galileo Galilei"}, 2},
        {"What is the capital of Australia?", {"A. Sydney", "B. Melbourne", "C. Canberra", "D. Perth"}, 3},
        {"Which planet is the largest?", {"A. Mars", "B. Earth", "C. Jupiter", "D. Saturn"}, 4},
        {"What is the most common color of hair in the world?", {"A. Black", "B. Brown", "C. Blonde", "D. Red"}, 5},
        {"Which animal is known for its ability to climb trees?", {"A. Cat", "B. Tiger", "C. Lion", "D. Monkey"}, 6},
        {"What is the meaning of the word 'entrepreneur'?", {"A. A person who owns and operates a business", "B. A person who is good at math", "C. A person who is creative", "D. A person who is ambitious"}, 1},
        {"Which scientist invented the theory of relativity?", {"A. Albert Einstein", "B. Isaac Newton", "C. Charles Darwin", "D. Galileo Galilei"}, 2},
        {"What is the capital of Australia?", {"A. Sydney", "B. Melbourne", "C. Canberra", "D. Perth"}, 3},
        {"Which planet is the largest?", {"A. Mars", "B. Earth", "C. Jupiter", "D. Saturn"}, 4}
    };

    // Print the questions
    for (int i = 0; i < MAX_QUESTIONS; i++)
    {
        printf("%s\n", questions[i].question);

        for (int j = 0; j < MAX_ANSWERS; j++)
        {
            printf("%s\n", questions[i].answers[j]);
        }

        printf("\n");
    }
}

int main()
{
    generateQuestions();

    return 0;
}