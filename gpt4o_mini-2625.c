//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char question[256];
    char options[4][128];
    char answer;
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

void displayQuestion(Question q) {
    printf("Q: %s\n", q.question);
    for (int i = 0; i < 4; i++)
        printf("%c: %s\n", 'A' + i, q.options[i]);
}

int checkAnswer(Question q, char userAnswer) {
    return (userAnswer == q.answer);
}

void takeExam(Question *questions, int questionCount, Student *student) {
    char userAnswer;
    student->score = 0;

    for (int i = 0; i < questionCount; i++) {
        displayQuestion(questions[i]);
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &userAnswer);
        if (checkAnswer(questions[i], userAnswer)) {
            printf("Correct!\n");
            student->score++;
        } else {
            printf("Wrong! The correct answer was %c\n", questions[i].answer);
        }
    }
}

void showResult(Student student, int totalQuestions) {
    printf("\nStudent: %s, Score: %d/%d\n", student.name, student.score, totalQuestions);
}

void initQuestions(Question *questions) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer = 'C';

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "What is the largest ocean on Earth?");
    strcpy(questions[2].options[0], "Atlantic Ocean");
    strcpy(questions[2].options[1], "Indian Ocean");
    strcpy(questions[2].options[2], "Arctic Ocean");
    strcpy(questions[2].options[3], "Pacific Ocean");
    questions[2].answer = 'D';

    strcpy(questions[3].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[3].options[0], "Charles Dickens");
    strcpy(questions[3].options[1], "William Shakespeare");
    strcpy(questions[3].options[2], "Leo Tolstoy");
    strcpy(questions[3].options[3], "Mark Twain");
    questions[3].answer = 'B';

    strcpy(questions[4].question, "What is the chemical symbol for water?");
    strcpy(questions[4].options[0], "O2");
    strcpy(questions[4].options[1], "H2O");
    strcpy(questions[4].options[2], "CO2");
    strcpy(questions[4].options[3], "NaCl");
    questions[4].answer = 'B';
}

int main() {
    int questionCount = 5;
    Question questions[questionCount];
    Student student;

    printf("Enter your name: ");
    fgets(student.name, sizeof(student.name), stdin);
    student.name[strcspn(student.name, "\n")] = 0; // remove newline

    initQuestions(questions);
    takeExam(questions, questionCount, &student);
    showResult(student, questionCount);

    return 0;
}