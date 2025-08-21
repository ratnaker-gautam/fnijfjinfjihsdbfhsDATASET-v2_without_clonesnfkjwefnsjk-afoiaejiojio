//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store question data
typedef struct {
    char question[256];
    char options[4][64];
    int correct_answer;
} Question;

// Structure to store student data
typedef struct {
    char name[64];
    int score;
} Student;

// Function to generate random number between min and max
int random_number(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to shuffle array elements
void shuffle_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        int random_index = random_number(i, size - 1);
        int temp = array[i];
        array[i] = array[random_index];
        array[random_index] = temp;
    }
}

// Function to load questions from file
Question *load_questions(char *filename, int *num_questions) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    char line[256];
    int num_lines = 0;
    while (fgets(line, sizeof(line), fp)) {
        num_lines++;
    }

    *num_questions = num_lines / 6;
    Question *questions = malloc(*num_questions * sizeof(Question));

    rewind(fp);
    int i = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (i % 6 == 0) {
            strcpy(questions[i / 6].question, line);
        } else if (i % 6 == 1) {
            strcpy(questions[i / 6].options[0], line);
        } else if (i % 6 == 2) {
            strcpy(questions[i / 6].options[1], line);
        } else if (i % 6 == 3) {
            strcpy(questions[i / 6].options[2], line);
        } else if (i % 6 == 4) {
            strcpy(questions[i / 6].options[3], line);
        } else if (i % 6 == 5) {
            questions[i / 6].correct_answer = atoi(line);
        }
        i++;
    }

    fclose(fp);
    return questions;
}

// Function to take quiz
void take_quiz(Question *questions, int num_questions) {
    int *answer_order = malloc(num_questions * sizeof(int));
    for (int i = 0; i < num_questions; i++) {
        answer_order[i] = i;
    }
    shuffle_array(answer_order, num_questions);

    int score = 0;
    for (int i = 0; i < num_questions; i++) {
        int question_index = answer_order[i];
        printf("%s", questions[question_index].question);
        for (int j = 0; j < 4; j++) {
            printf(" %d. %s", j + 1, questions[question_index].options[j]);
        }
        printf("? ");
        int answer;
        scanf("%d", &answer);
        if (answer == questions[question_index].correct_answer) {
            score++;
        }
    }

    printf("Your score: %d/%d\n", score, num_questions);
    free(answer_order);
}

// Main function
int main() {
    srand(time(NULL));

    int num_questions;
    Question *questions = load_questions("questions.txt", &num_questions);
    if (questions == NULL) {
        return 1;
    }

    take_quiz(questions, num_questions);

    free(questions);
    return 0;
}