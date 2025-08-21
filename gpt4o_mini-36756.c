//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_QUESTIONS 10

typedef struct {
    char question[256];
    char options[4][100];
    char correct_answer;
} Question;

typedef struct {
    char name[100];
    int score;
} Student;

Question questions[MAX_QUESTIONS];
Student students[MAX_STUDENTS];
int total_students = 0;

void initializeQuestions() {
    strcpy(questions[0].question, "What are the three states of matter?");
    strcpy(questions[0].options[0], "A. Solid");
    strcpy(questions[0].options[1], "B. Liquid");
    strcpy(questions[0].options[2], "C. Gas");
    strcpy(questions[0].options[3], "D. All of the above");
    questions[0].correct_answer = 'D';

    strcpy(questions[1].question, "What is the capital of France?");
    strcpy(questions[1].options[0], "A. London");
    strcpy(questions[1].options[1], "B. Paris");
    strcpy(questions[1].options[2], "C. Rome");
    strcpy(questions[1].options[3], "D. Berlin");
    questions[1].correct_answer = 'B';

    // Add more questions for an online exam
    for (int i = 2; i < MAX_QUESTIONS; i++) {
        sprintf(questions[i].question, "Dummy Question %d?", i + 1);
        strcpy(questions[i].options[0], "A. Option 1");
        strcpy(questions[i].options[1], "B. Option 2");
        strcpy(questions[i].options[2], "C. Option 3");
        strcpy(questions[i].options[3], "D. Option 4");
        questions[i].correct_answer = 'A'; // Just a placeholder
    }
}

void takeExam(Student *student) {
    student->score = 0;
    printf("Let's start the exam for %s! Hope you’ve had your coffee!\n\n", student->name);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%d. %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }

        printf("Your answer: ");
        char answer;
        scanf(" %c", &answer);

        if (answer == questions[i].correct_answer) {
            printf("Ding ding ding! Correct! 🎉\n");
            student->score++;
        } else {
            printf("Oops! Wrong answer. The correct one was %c. Better luck next time!\n\n", questions[i].correct_answer);
        }
    }

    printf("\nExam complete! Your total score is %d out of %d.\n", student->score, MAX_QUESTIONS);
}

void displayResults() {
    printf("\n~ Results ~\n");
    for (int i = 0; i < total_students; i++) {
        printf("%s scored %d points.\n", students[i].name, students[i].score);
    }
}

int main() {
    initializeQuestions();
    
    char proceed;
    do {
        if (total_students >= MAX_STUDENTS) {
            printf("Sorry, we can't take more students! We are full like a student after an all-you-can-eat buffet!\n");
            break;
        }

        printf("\nEnter the name of the student: ");
        scanf("%s", students[total_students].name);
        takeExam(&students[total_students]);
        total_students++;

        printf("Do you want to add another student? (Y/N): ");
        scanf(" %c", &proceed);
    } while (proceed == 'Y' || proceed == 'y');

    displayResults();

    return 0;
}