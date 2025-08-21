//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Question {
    char question[256];
    char options[4][64];
    int correctAnswer;
};

struct Exam {
    char name[64];
    int numQuestions;
    struct Question questions[10];
};

struct Student {
    char name[64];
    int numExams;
    struct Exam exams[10];
};

int main() {
    // Create a student
    struct Student student;
    strcpy(student.name, "John Doe");
    student.numExams = 0;

    // Create an exam
    struct Exam exam;
    strcpy(exam.name, "Exam 1");
    exam.numQuestions = 5;

    // Add questions to the exam
    strcpy(exam.questions[0].question, "What is the capital of France?");
    strcpy(exam.questions[0].options[0], "Paris");
    strcpy(exam.questions[0].options[1], "London");
    strcpy(exam.questions[0].options[2], "Rome");
    strcpy(exam.questions[0].options[3], "Berlin");
    exam.questions[0].correctAnswer = 0;

    strcpy(exam.questions[1].question, "Who is the author of Hamlet?");
    strcpy(exam.questions[1].options[0], "William Shakespeare");
    strcpy(exam.questions[1].options[1], "Jane Austen");
    strcpy(exam.questions[1].options[2], "Charles Dickens");
    strcpy(exam.questions[1].options[3], "Mark Twain");
    exam.questions[1].correctAnswer = 0;

    strcpy(exam.questions[2].question, "What is the chemical symbol for gold?");
    strcpy(exam.questions[2].options[0], "Au");
    strcpy(exam.questions[2].options[1], "Ag");
    strcpy(exam.questions[2].options[2], "Cu");
    strcpy(exam.questions[2].options[3], "Fe");
    exam.questions[2].correctAnswer = 0;

    strcpy(exam.questions[3].question, "What is the largest planet in our solar system?");
    strcpy(exam.questions[3].options[0], "Jupiter");
    strcpy(exam.questions[3].options[1], "Saturn");
    strcpy(exam.questions[3].options[2], "Uranus");
    strcpy(exam.questions[3].options[3], "Neptune");
    exam.questions[3].correctAnswer = 0;

    strcpy(exam.questions[4].question, "What is the name of the process by which plants convert sunlight into energy?");
    strcpy(exam.questions[4].options[0], "Photosynthesis");
    strcpy(exam.questions[4].options[1], "Respiration");
    strcpy(exam.questions[4].options[2], "Fermentation");
    strcpy(exam.questions[4].options[3], "Glycolysis");
    exam.questions[4].correctAnswer = 0;

    // Add the exam to the student
    student.exams[student.numExams++] = exam;

    // Print the student's information
    printf("Student: %s\n", student.name);
    printf("Number of exams: %d\n", student.numExams);

    // Print the exam's information
    for (int i = 0; i < student.numExams; i++) {
        printf("Exam: %s\n", student.exams[i].name);
        printf("Number of questions: %d\n", student.exams[i].numQuestions);

        // Print the questions
        for (int j = 0; j < student.exams[i].numQuestions; j++) {
            printf("Question: %s\n", student.exams[i].questions[j].question);

            // Print the options
            for (int k = 0; k < 4; k++) {
                printf("Option %d: %s\n", k + 1, student.exams[i].questions[j].options[k]);
            }

            // Print the correct answer
            printf("Correct answer: %d\n", student.exams[i].questions[j].correctAnswer);
        }
    }

    return 0;
}