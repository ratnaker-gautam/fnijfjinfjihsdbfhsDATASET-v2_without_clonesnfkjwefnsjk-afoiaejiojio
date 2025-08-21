//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

struct Exam {
    int id;
    char *name;
    int duration;
    int num_questions;
    char **questions;
    int *answers;
};

struct Student {
    int id;
    char *name;
    int num_exams;
    struct Exam **exams;
};

struct ThreadArgs {
    struct Student *student;
    struct Exam *exam;
};

void *exam_thread(void *args) {
    struct ThreadArgs *thread_args = (struct ThreadArgs *)args;
    struct Student *student = thread_args->student;
    struct Exam *exam = thread_args->exam;

    printf("Student %d is taking exam %d\n", student->id, exam->id);

    // Simulate student taking the exam
    sleep(exam->duration);

    // Generate random answers
    for (int i = 0; i < exam->num_questions; i++) {
        exam->answers[i] = rand() % 4 + 1;
    }

    printf("Student %d has finished exam %d\n", student->id, exam->id);

    return NULL;
}

int main() {
    // Create a list of students
    struct Student students[] = {
        {1, "Alice", 0, NULL},
        {2, "Bob", 0, NULL},
        {3, "Carol", 0, NULL},
        {4, "Dave", 0, NULL},
        {5, "Eve", 0, NULL},
    };

    // Create a list of exams
    struct Exam exams[] = {
        {1, "Math", 60, 10, NULL, NULL},
        {2, "Science", 60, 10, NULL, NULL},
        {3, "History", 60, 10, NULL, NULL},
        {4, "English", 60, 10, NULL, NULL},
        {5, "Geography", 60, 10, NULL, NULL},
    };

    // Allocate memory for exam questions and answers
    for (int i = 0; i < 5; i++) {
        exams[i].questions = malloc(sizeof(char *) * exams[i].num_questions);
        exams[i].answers = malloc(sizeof(int) * exams[i].num_questions);
    }

    // Generate random exam questions
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < exams[i].num_questions; j++) {
            exams[i].questions[j] = malloc(256);
            sprintf(exams[i].questions[j], "Question %d of exam %d", j + 1, exams[i].id);
        }
    }

    // Assign exams to students
    for (int i = 0; i < 5; i++) {
        students[i].num_exams = 2;
        students[i].exams = malloc(sizeof(struct Exam *) * students[i].num_exams);
        students[i].exams[0] = &exams[i];
        students[i].exams[1] = &exams[i + 2];
    }

    // Create a thread for each student
    pthread_t threads[5];
    for (int i = 0; i < 5; i++) {
        struct ThreadArgs *thread_args = malloc(sizeof(struct ThreadArgs));
        thread_args->student = &students[i];
        thread_args->exam = &exams[i];
        pthread_create(&threads[i], NULL, exam_thread, thread_args);
    }

    // Join all the threads
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    for (int i = 0; i < 5; i++) {
        printf("Student %d:\n", students[i].id);
        for (int j = 0; j < students[i].num_exams; j++) {
            printf("  Exam %d: ", students[i].exams[j]->id);
            for (int k = 0; k < students[i].exams[j]->num_questions; k++) {
                printf("%d ", students[i].exams[j]->answers[k]);
            }
            printf("\n");
        }
    }

    // Free the allocated memory
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < exams[i].num_questions; j++) {
            free(exams[i].questions[j]);
        }
        free(exams[i].questions);
        free(exams[i].answers);
    }

    return 0;
}