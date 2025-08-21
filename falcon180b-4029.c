//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_CHOICES 4
#define MAX_STUDENTS 100
#define MAX_NAME_LEN 50
#define MAX_ANSWER_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Student;

typedef struct {
    char question[MAX_ANSWER_LEN];
    char choices[MAX_CHOICES][MAX_ANSWER_LEN];
    int correct_choice;
} Question;

void read_questions(Question questions[]) {
    FILE *fp;
    char line[MAX_ANSWER_LEN];

    fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error opening questions file.\n");
        exit(1);
    }

    int i = 0;
    while (fgets(line, MAX_ANSWER_LEN, fp)!= NULL) {
        strcpy(questions[i].question, line);
        char *token = strtok(line, "\n");
        int j = 0;
        while (token!= NULL && j < MAX_CHOICES) {
            strcpy(questions[i].choices[j], token);
            token = strtok(NULL, "\n");
            j++;
        }
        questions[i].correct_choice = rand() % MAX_CHOICES;
        i++;
    }

    fclose(fp);
}

void take_exam(Question questions[], int num_questions, Student students[]) {
    int i, j, correct_answers = 0;

    for (i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (j = 0; j < MAX_CHOICES; j++) {
            printf("%d. %s\n", j+1, questions[i].choices[j]);
        }

        int choice;
        scanf("%d", &choice);

        if (choice == questions[i].correct_choice) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d correct.\n", correct_answers, num_questions);
}

int main() {
    Question questions[MAX_QUESTIONS];
    Student students[MAX_STUDENTS];
    int num_questions, num_students;

    read_questions(questions);
    printf("How many students are taking the exam? ");
    scanf("%d", &num_students);

    printf("Enter the names of the students:\n");
    for (int i = 0; i < num_students; i++) {
        scanf("%s", students[i].name);
    }

    take_exam(questions, MAX_QUESTIONS, students);

    return 0;
}