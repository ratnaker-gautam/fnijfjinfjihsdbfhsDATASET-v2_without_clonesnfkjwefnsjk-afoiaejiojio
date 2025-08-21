//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_QUESTIONS 10
#define NUM_OPTIONS 3

// Define the questions and answer options as an array of strings
char* questions[] = {"What is the capital of India?", "What is the largest mammal?", "What is the smallest planet?", "What is the tallest mountain in the world?", "What is the shortest day of the year?", "What is the longest river in Europe?", "What is the hottest planet in our solar system?", "What is the most populated country in the world?", "What is the largest ocean in the world?", "What is the largest continent?"};
char* options[][NUM_OPTIONS] = {{"Mumbai", "Delhi", "Bangalore"}, {"Blue Whale", "Elephant", "Lion"}, {"Venus", "Mars", "Jupiter"}, {"Mount Everest", "K2", "Kangchenjunga"}, {"June 21", "December 21", "March 21"}, {"Danube", "Volga", "Nile"}, {"Venus", "Mars", "Jupiter"}, {"China", "India", "United States"}, {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean"}, {"Asia", "Africa", "North America"}};
int correct_answers[NUM_QUESTIONS] = {3, 0, 2, 1, 0, 2, 1, 2, 2, 3};

// Function to randomly select a question and its corresponding answer options
void select_question(int* question_num)
{
    *question_num = rand() % NUM_QUESTIONS;
}

// Function to display a question and its answer options to the user
void display_question(int question_num)
{
    printf("%d. %s\n", question_num + 1, questions[question_num]);
    for (int i = 0; i < NUM_OPTIONS; i++)
    {
        printf("%d. %s\n", i + 1, options[question_num][i]);
    }
}

// Function to get the user's answer and check its correctness
int get_answer(int question_num)
{
    int answer_num = 0;
    printf("Enter your answer (1-%d): ", NUM_OPTIONS);
    scanf("%d", &answer_num);

    if (answer_num < 1 || answer_num > NUM_OPTIONS)
    {
        printf("Invalid answer.\n");
        return 0;
    }

    if (answer_num == correct_answers[question_num])
    {
        printf("Correct!\n");
        return 1;
    }
    else
    {
        printf("Incorrect.\n");
        return 0;
    }
}

// Main function
int main()
{
    int question_num = -1;
    int correct = 0;

    srand(time(NULL));

    while (question_num!= -1)
    {
        select_question(&question_num);
        display_question(question_num);
        int answer = get_answer(question_num);
        if (answer)
        {
            correct++;
            printf("Correct!\n");
        }
        else
        {
            printf("Incorrect.\n");
        }
    }

    printf("You got %d out of %d questions correct.\n", correct, NUM_QUESTIONS);

    return 0;
}