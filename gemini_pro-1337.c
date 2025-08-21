//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a question
typedef struct question {
    char question[100];
    char options[4][50];
    int correct_option;
} question;

// Function to read questions from a file
void read_questions(question questions[], int *num_questions) {
    FILE *fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error opening questions file!\n");
        exit(1);
    }
    
    char line[200];
    int i = 0;
    while (fgets(line, 200, fp)) {
        // Parse the question
        char *ptr = strtok(line, "|");
        strcpy(questions[i].question, ptr);
        
        // Parse the options
        for (int j = 0; j < 4; j++) {
            ptr = strtok(NULL, "|");
            strcpy(questions[i].options[j], ptr);
        }
        
        // Get the correct option
        ptr = strtok(NULL, "|");
        questions[i].correct_option = atoi(ptr);
        
        i++;
    }
    
    fclose(fp);
    *num_questions = i;
}

// Function to print a question
void print_question(question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

// Function to check the answer
int check_answer(question q, int answer) {
    return q.correct_option == answer;
}

// Function to conduct the exam
void conduct_exam(question questions[], int num_questions) {
    int score = 0;
    for (int i = 0; i < num_questions; i++) {
        print_question(questions[i]);
        int answer;
        printf("Enter your answer (1-4): ");
        scanf("%d", &answer);
        if (check_answer(questions[i], answer)) {
            score++;
        }
    }
    
    printf("Your score is %d out of %d\n", score, num_questions);
}

int main() {
    // Read questions from file
    question questions[100];
    int num_questions;
    read_questions(questions, &num_questions);
    
    // Conduct the exam
    conduct_exam(questions, num_questions);
    
    return 0;
}