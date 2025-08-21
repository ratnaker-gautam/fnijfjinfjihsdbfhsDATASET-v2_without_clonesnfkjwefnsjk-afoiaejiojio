//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// C Automated Fortune Teller

typedef struct {
    char *question;
    char **answers;
    int num_answers;
} question_t;

// Create a static array of questions and answers
question_t questions[] = {
    {
        .question = "What will I have for dinner tonight?",
        .answers = (char*[]){"Pizza", "Pasta", "Tacos", "Burgers", "Salad"},
        .num_answers = 5
    },
    {
        .question = "What should I wear tomorrow?",
        .answers = (char*[]){"Dress", "Shirt and pants", "Jeans and T-shirt", "Shorts and T-shirt", "Pajamas"},
        .num_answers = 5
    },
    {
        .question = "What should I do this weekend?",
        .answers = (char*[]){"Go to the movies", "Go to the park", "Go shopping", "Stay home and relax", "Go to a concert"},
        .num_answers = 5
    },
    {
        .question = "What will I be doing in 10 years?",
        .answers = (char*[]){"Working as a doctor", "Working as a lawyer", "Working as a teacher", "Working as a software engineer", "Working as a stay-at-home parent"},
        .num_answers = 5
    },
    {
        .question = "What is my lucky number?",
        .answers = (char*[]){"7", "13", "21", "37", "42"},
        .num_answers = 5
    }
};

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get a random question
    int question_index = rand() % (sizeof(questions) / sizeof(question_t));
    question_t question = questions[question_index];

    // Get a random answer
    int answer_index = rand() % question.num_answers;
    char *answer = question.answers[answer_index];

    // Print the question and answer
    printf("%s\n", question.question);
    printf("Answer: %s\n", answer);

    return 0;
}