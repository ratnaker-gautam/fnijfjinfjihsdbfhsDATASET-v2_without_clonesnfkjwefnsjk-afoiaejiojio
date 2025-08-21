//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of questions in the exam
#define NUM_QUESTIONS 10

// Define the maximum length of a question
#define MAX_QUESTION_LENGTH 100

// Define the maximum number of answers per question
#define MAX_ANSWERS_PER_QUESTION 4

// Define the maximum length of an answer
#define MAX_ANSWER_LENGTH 100

// Define the maximum number of students taking the exam
#define MAX_STUDENTS 100

// Define the maximum length of a student's name
#define MAX_STUDENT_NAME_LENGTH 50

// Define the maximum length of a student's score
#define MAX_SCORE_LENGTH 10

// Define the structure of a question
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char answers[MAX_ANSWERS_PER_QUESTION][MAX_ANSWER_LENGTH];
    int correct_answer;
} Question;

// Define the structure of a student
typedef struct {
    char name[MAX_STUDENT_NAME_LENGTH];
    int score;
} Student;

// Create an array of questions
Question questions[] = {
    {"What is the capital of France?", {"Paris", "London", "Rome", "Madrid"}, 0},
    {"What is the largest ocean in the world?", {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"}, 0},
    {"Who is the author of the Harry Potter series?", {"J.K. Rowling", "Stephenie Meyer", "Suzanne Collins", "Veronica Roth"}, 0},
    {"What is the chemical symbol for gold?", {"Au", "Ag", "Cu", "Fe"}, 0},
    {"What is the name of the largest moon in the solar system?", {"Ganymede", "Titan", "Callisto", "Io"}, 0},
    {"What is the highest mountain in the world?", {"Mount Everest", "K2", "Kangchenjunga", "Lhotse"}, 0},
    {"What is the name of the longest river in the world?", {"Nile River", "Amazon River", "Mississippi River", "Yangtze River"}, 0},
    {"What is the name of the largest desert in the world?", {"Sahara Desert", "Gobi Desert", "Atacama Desert", "Antarctic Polar Desert"}, 0},
    {"What is the name of the largest country in the world?", {"Russia", "Canada", "China", "United States"}, 0},
    {"What is the name of the most populous country in the world?", {"China", "India", "United States", "Indonesia"}, 0}
};

// Create an array of students
Student students[] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Carol", 0},
    {"Dave", 0},
    {"Eve", 0}
};

// Get a random number between two numbers
int get_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Shuffle the order of the questions
void shuffle_questions() {
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        int j = get_random_number(i, NUM_QUESTIONS - 1);
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

// Shuffle the order of the answers for each question
void shuffle_answers() {
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        for (int j = 0; j < MAX_ANSWERS_PER_QUESTION; j++) {
            int k = get_random_number(j, MAX_ANSWERS_PER_QUESTION - 1);
            char temp[MAX_ANSWER_LENGTH];
            strcpy(temp, questions[i].answers[j]);
            strcpy(questions[i].answers[j], questions[i].answers[k]);
            strcpy(questions[i].answers[k], temp);
        }
    }
}

// Print the questions and answers to the console
void print_questions() {
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        printf("%d. %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_ANSWERS_PER_QUESTION; j++) {
            printf("    %d. %s\n", j + 1, questions[i].answers[j]);
        }
    }
}

// Get the answers from the students
void get_answers() {
    for (int i = 0; i < MAX_STUDENTS; i++) {
        printf("Enter your name: ");
        scanf("%s", students[i].name);
        for (int j = 0; j < NUM_QUESTIONS; j++) {
            int answer;
            printf("Enter your answer for question %d: ", j + 1);
            scanf("%d", &answer);
            if (answer == questions[j].correct_answer) {
                students[i].score++;
            }
        }
    }
}

// Print the scores of the students
void print_scores() {
    printf("Scores:\n");
    for (int i = 0; i < MAX_STUDENTS; i++) {
        printf("%s: %d\n", students[i].name, students[i].score);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Shuffle the order of the questions
    shuffle_questions();

    // Shuffle the order of the answers for each question
    shuffle_answers();

    // Print the questions and answers to the console
    print_questions();

    // Get the answers from the students
    get_answers();

    // Print the scores of the students
    print_scores();

    return 0;
}