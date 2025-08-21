//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4
#define MAX_ANSWER_LENGTH 20

struct question {
    char q[MAX_ANSWER_LENGTH];
    int mark;
    char options[MAX_OPTIONS][MAX_ANSWER_LENGTH];
};

struct candidate {
    char name[MAX_NAME_LENGTH];
    int enrollment;
    int total_marks;
};

int main() {
    struct question questions[MAX_QUESTIONS];
    struct candidate candidate;
    int q_no, option, mark;
    char name[MAX_NAME_LENGTH];
    int i;

    printf("Welcome to the Romantic Exam System!\n");
    printf("Where love blossoms with every correct answer!\n");

    // Initializing Questions
    strcpy(questions[0].q, "What is the name of the star that twinkles the brightest in the night sky?");
    strcpy(questions[0].options[0], "Mars");
    strcpy(questions[0].options[1], "Venus");
    strcpy(questions[0].options[2], "Jupiter");
    strcpy(questions[0].options[3], "Sun");
    questions[0].mark = 10;

    strcpy(questions[1].q, "Which flower is said to represent eternal love?");
    strcpy(questions[1].options[0], "Lily");
    strcpy(questions[1].options[1], "Rose");
    strcpy(questions[1].options[2], "Daisy");
    strcpy(questions[1].options[3], "Tulip");
    questions[1].mark = 20;

    // Loop for user input and checking answer
    for (i = 0; i < 2; i++) {
        printf("\nEnter your name: ");
        scanf("%s", name);
        printf("Enter your enrollment number: ");
        scanf("%d", &candidate.enrollment);
        strcpy(candidate.name, name);

        printf("\nQuestion %d:\n%s\n", i + 1, questions[i].q);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Enter your answer: ");
        scanf("%d", &option);

        // Checking answer and giving marks
        if (option - 1 == questions[i].mark) {
            printf("Congratulations! You've answered correctly.\n");
            candidate.total_marks += questions[i].mark;
            mark = 1;
        } else {
            printf("Sorry, that's incorrect. The correct answer was: %s\n", questions[i].options[questions[i].mark - 1]);
            mark = 0;
        }

        printf("You've earned %d marks for this question.\n", mark * questions[i].mark);
    }

    // Displaying total marks
    printf("\n%s, your total marks are: %d\n", candidate.name, candidate.total_marks);

    return 0;
}