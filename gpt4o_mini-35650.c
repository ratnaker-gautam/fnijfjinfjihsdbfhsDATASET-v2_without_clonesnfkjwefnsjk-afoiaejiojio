//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_LEN 100

typedef struct {
    char question[MAX_LEN];
    char options[4][MAX_LEN];
    char answer;
} Question;

typedef struct {
    char name[MAX_LEN];
    int score;
} Student;

void displayTitle() {
    printf("====================================\n");
    printf("      The Romance of Knowledge       \n");
    printf("   A Heartfelt Online Examination    \n");
    printf("====================================\n");
}

void getStudentInfo(Student *student) {
    printf("Dearest Scholar, what name does your heart sing?\n");
    fgets(student->name, MAX_LEN, stdin);
    student->name[strcspn(student->name, "\n")] = 0; // Remove newline
    student->score = 0;
}

void initializeQuestions(Question *questions) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "a) Berlin");
    strcpy(questions[0].options[1], "b) Madrid");
    strcpy(questions[0].options[2], "c) Paris");
    strcpy(questions[0].options[3], "d) Rome");
    questions[0].answer = 'c';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "a) Earth");
    strcpy(questions[1].options[1], "b) Mars");
    strcpy(questions[1].options[2], "c) Venus");
    strcpy(questions[1].options[3], "d) Jupiter");
    questions[1].answer = 'b';

    strcpy(questions[2].question, "What is the largest ocean on Earth?");
    strcpy(questions[2].options[0], "a) Indian Ocean");
    strcpy(questions[2].options[1], "b) Atlantic Ocean");
    strcpy(questions[2].options[2], "c) Arctic Ocean");
    strcpy(questions[2].options[3], "d) Pacific Ocean");
    questions[2].answer = 'd';

    strcpy(questions[3].question, "In which continent is Egypt located?");
    strcpy(questions[3].options[0], "a) Asia");
    strcpy(questions[3].options[1], "b) Africa");
    strcpy(questions[3].options[2], "c) Europe");
    strcpy(questions[3].options[3], "d) Australia");
    questions[3].answer = 'b';

    strcpy(questions[4].question, "What is the chemical symbol for gold?");
    strcpy(questions[4].options[0], "a) Au");
    strcpy(questions[4].options[1], "b) Ag");
    strcpy(questions[4].options[2], "c) Fe");
    strcpy(questions[4].options[3], "d) Pb");
    questions[4].answer = 'a';
}

void conductExamination(Student student, Question *questions) {
    char response;
    printf("\nAh, my beloved %s, let us embark on this journey of knowledge together!\n\n", student.name);
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        
        printf("Your answer (a/b/c/d): ");
        scanf(" %c", &response);

        if (response == questions[i].answer) {
            printf("A correct answer! Your mind shines brightly!\n\n");
            student.score++;
        } else {
            printf("Alas, that was not the correct answer. But fear not, my dear!\n\n");
        }
    }
}

void displayResults(Student student) {
    printf("====================================\n");
    printf("         Our Lovely Scholar         \n");
    printf("Name: %s\n", student.name);
    printf("Your score is: %d out of %d\n", student.score, MAX_QUESTIONS);
    printf("====================================\n");
    printf("Thank you for your participation, %s. Every answer is a step towards wisdom!\n", student.name);
}

int main() {
    Student student;
    Question questions[MAX_QUESTIONS];

    displayTitle();
    getStudentInfo(&student);
    initializeQuestions(questions);
    conductExamination(student, questions);
    displayResults(student);

    return 0;
}