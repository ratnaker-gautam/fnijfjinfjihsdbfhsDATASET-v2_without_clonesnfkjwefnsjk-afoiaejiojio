//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_QUESTIONS 10
#define MAX_LENGTH 256
#define MAX_STUDENTS 5

typedef struct {
    char question[MAX_LENGTH];
    char options[4][MAX_LENGTH];
    char answer;
} Question;

typedef struct {
    int student_id;
    Question* questions;
    int score;
} StudentData;

Question questions[MAX_QUESTIONS];
pthread_mutex_t lock;

void* take_exam(void* arg) {
    StudentData* data = (StudentData*)arg;
    int score = 0;

    printf("Student %d, starting the exam...\n", data->student_id);
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Q%d: %s\n", i + 1, data->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("Option %d: %s\n", j + 1, data->questions[i].options[j]);
        }
        
        printf("Your answer (a/b/c/d): ");
        char answer;
        scanf(" %c", &answer);

        if (answer == data->questions[i].answer) {
            score++;
        }
    }

    pthread_mutex_lock(&lock);
    data->score = score;
    printf("Student %d finished the exam with a score of %d/%d.\n", data->student_id, score, MAX_QUESTIONS);
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

void initialize_questions() {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "a) Berlin");
    strcpy(questions[0].options[1], "b) Madrid");
    strcpy(questions[0].options[2], "c) Paris");
    strcpy(questions[0].options[3], "d) Rome");
    questions[0].answer = 'c';

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "a) 3");
    strcpy(questions[1].options[1], "b) 4");
    strcpy(questions[1].options[2], "c) 5");
    strcpy(questions[1].options[3], "d) 6");
    questions[1].answer = 'b';

    // Initialize other questions
    strcpy(questions[2].question, "What is the largest planet in our solar system?");
    strcpy(questions[2].options[0], "a) Earth");
    strcpy(questions[2].options[1], "b) Mars");
    strcpy(questions[2].options[2], "c) Jupiter");
    strcpy(questions[2].options[3], "d) Saturn");
    questions[2].answer = 'c';

    strcpy(questions[3].question, "What is H2O commonly known as?");
    strcpy(questions[3].options[0], "a) Water");
    strcpy(questions[3].options[1], "b) Alcohol");
    strcpy(questions[3].options[2], "c) Hydrogen");
    strcpy(questions[3].options[3], "d) Oxygen");
    questions[3].answer = 'a';

    strcpy(questions[4].question, "What is the square root of 16?");
    strcpy(questions[4].options[0], "a) 2");
    strcpy(questions[4].options[1], "b) 4");
    strcpy(questions[4].options[2], "c) 8");
    strcpy(questions[4].options[3], "d) 16");
    questions[4].answer = 'b';

    // Add more questions as needed
    for (int i = 5; i < MAX_QUESTIONS; i++) {
        sprintf(questions[i].question, "Question %d", i + 1);
        strcpy(questions[i].options[0], "a) Option 1");
        strcpy(questions[i].options[1], "b) Option 2");
        strcpy(questions[i].options[2], "c) Option 3");
        strcpy(questions[i].options[3], "d) Option 4");
        questions[i].answer = 'a'; // For simplicity
    }
}

int main() {
    pthread_t students[MAX_STUDENTS];
    StudentData student_data[MAX_STUDENTS];
    pthread_mutex_init(&lock, NULL);

    initialize_questions();

    for (int i = 0; i < MAX_STUDENTS; i++) {
        student_data[i].student_id = i + 1;
        student_data[i].questions = questions;
        student_data[i].score = 0;

        pthread_create(&students[i], NULL, take_exam, (void*)&student_data[i]);
    }

    for (int i = 0; i < MAX_STUDENTS; i++) {
        pthread_join(students[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    printf("All students have completed the exam.\n");
    return 0;
}