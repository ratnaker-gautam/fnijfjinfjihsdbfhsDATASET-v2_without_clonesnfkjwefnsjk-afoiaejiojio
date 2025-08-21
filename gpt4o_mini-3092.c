//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correctAnswer; // Index of the correct answer
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

Question questions[MAX_QUESTIONS];
int totalQuestions = 0;

void addQuestion(const char* question, char options[][256], int correctAnswer) {
    if (totalQuestions >= MAX_QUESTIONS) {
        printf("Cannot add more questions. Limit reached.\n");
        return;
    }
    strncpy(questions[totalQuestions].question, question, 256);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        strncpy(questions[totalQuestions].options[i], options[i], 256);
    }
    questions[totalQuestions].correctAnswer = correctAnswer;
    totalQuestions++;
}

void startExam(Student *student) {
    int answer;
    student->score = 0;

    printf("Welcome to the Online Examination System, %s!\n", student->name);
    printf("You will be presented with %d questions.\n", totalQuestions);
    
    for (int i = 0; i < totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }

        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);

        if (answer == questions[i].correctAnswer + 1) { // +1 for user-friendly index
            printf("Correct!\n");
            student->score++;
        } else {
            printf("Incorrect. The correct answer was: %s\n", questions[i].options[questions[i].correctAnswer]);
        }
    }
    printf("\nExam finished! Your total score: %d out of %d\n", student->score, totalQuestions);
}

int main() {
    // Sample Questions
    char options1[MAX_OPTIONS][256] = {"C", "C++", "Java", "Python", "Ruby"};
    addQuestion("Which of the following is an Object-oriented programming language?", options1, 1);

    char options2[MAX_OPTIONS][256] = {"HTML", "CSS", "JavaScript", "Python", "SQL"};
    addQuestion("Which language is primarily used for web development?", options2, 2);

    char options3[MAX_OPTIONS][256] = {"100", "1000", "10000", "100000", "1000000"};
    addQuestion("What is 10 raised to the power of 5?", options3, 3);

    char options4[MAX_OPTIONS][256] = {"Earth", "Mars", "Venus", "Saturn", "Jupiter"};
    addQuestion("Which planet is known as the Red Planet?", options4, 1);

    char options5[MAX_OPTIONS][256] = {"H2O", "CO2", "N2", "O2", "H2"};
    addQuestion("What is the chemical formula for water?", options5, 0);

    // Initialize student
    Student student;
    printf("Enter your name: ");
    scanf("%s", student.name);

    // Start the exam
    startExam(&student);

    return 0;
}