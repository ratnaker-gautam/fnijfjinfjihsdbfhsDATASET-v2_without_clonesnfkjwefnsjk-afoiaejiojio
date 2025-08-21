//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 20
#define MAX_ANSWERS 10

// Structure to hold a question and its possible answers
typedef struct {
    char question[100];
    char answers[MAX_ANSWERS][20];
} question_t;

// Array to store questions and their answers
question_t questions[MAX_QUESTIONS];

// Function to generate a random question and its answers
void generate_question(question_t *q) {
    // Generate a random topic from a list of topics
    char topic[20];
    srand(time(NULL));
    int topic_index = rand() % 5;
    switch (topic_index) {
        case 0:
            strcpy(topic, "History");
            break;
        case 1:
            strcpy(topic, "Science");
            break;
        case 2:
            strcpy(topic, "Literature");
            break;
        case 3:
            strcpy(topic, "Mathematics");
            break;
        case 4:
            strcpy(topic, "Geography");
            break;
    }

    // Generate a random question based on the topic
    char question[100];
    switch (topic_index) {
        case 0:
            sprintf(question, "What was the name of the first permanent English settlement in North America?");
            break;
        case 1:
            sprintf(question, "Who is credited with the discovery of the theory of gravity?");
            break;
        case 2:
            sprintf(question, "What is the title of the famous novel by Jane Austen?");
            break;
        case 3:
            sprintf(question, "What is the formula for the area of a circle?");
            break;
        case 4:
            sprintf(question, "What is the capital of France?");
            break;
    }

    // Generate random possible answers for the question
    for (int i = 0; i < MAX_ANSWERS; i++) {
        char answer[20];
        switch (topic_index) {
            case 0:
                sprintf(answer, "Jamestown");
                break;
            case 1:
                sprintf(answer, "Isaac Newton");
                break;
            case 2:
                sprintf(answer, "Pride and Prejudice");
                break;
            case 3:
                sprintf(answer, "pi * r^2");
                break;
            case 4:
                sprintf(answer, "Paris");
                break;
        }
        strcpy(questions[i].answers[i], answer);
    }
}

int main() {
    // Initialize the number of correct answers and the score
    int correct_answers = 0;
    int score = 0;

    // Generate 20 random questions and their answers
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        generate_question(&questions[i]);
    }

    // Print the questions and their answers
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%d. %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("   %s\n", questions[i].answers[j]);
        }
    }

    // Ask the user to select an answer for each question
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        int answer_index = -1;
        printf("What is your answer for question %d? ", i + 1);
        scanf("%d", &answer_index);

        // Check if the answer is correct
        if (answer_index == 0) {
            correct_answers++;
            score += 10;
        } else if (answer_index == 1) {
            correct_answers++;
            score += 5;
        } else {
            correct_answers++;
        }

        // Print the correct answer and the score
        printf("Correct! The answer is %s\n", questions[i].answers[answer_index]);
        printf("Your score is %d\n", score);
    }

    // Print the final score and the number of correct answers
    printf("Your final score is %d\n", score);
    printf("You got %d correct answers out of %d\n", correct_answers, MAX_QUESTIONS);

    return 0;
}