//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

#define MAX_QUESTIONS 100
#define MAX_STUDENTS 100
#define MAX_ANSWERS 10

struct question {
    char *question;
    char *answers[MAX_ANSWERS];
    int correct_answer;
};

struct student {
    int id;
    char *name;
    int score;
};

struct exam {
    char *name;
    struct question questions[MAX_QUESTIONS];
    int num_questions;
    struct student students[MAX_STUDENTS];
    int num_students;
};

struct thread_data {
    struct exam *exam;
    int student_id;
};

void *student_thread(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;
    struct exam *exam = data->exam;
    int student_id = data->student_id;

    int score = 0;
    for (int i = 0; i < exam->num_questions; i++) {
        char answer;
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            if (exam->questions[i].answers[j] == NULL) {
                break;
            }
            printf("    %c. %s\n", 'A' + j, exam->questions[i].answers[j]);
        }
        printf("Your answer: ");
        scanf(" %c", &answer);
        if (answer == 'A' + exam->questions[i].correct_answer) {
            score++;
        }
    }

    exam->students[student_id].score = score;

    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <exam file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    struct exam exam;
    memset(&exam, 0, sizeof(exam));

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] == '#') {
            continue;
        }

        char *ptr = strtok(line, ",");
        if (ptr == NULL) {
            continue;
        }

        if (strcmp(ptr, "name") == 0) {
            exam.name = strdup(strtok(NULL, ","));
        } else if (strcmp(ptr, "question") == 0) {
            exam.questions[exam.num_questions].question = strdup(strtok(NULL, ","));
            for (int i = 0; i < MAX_ANSWERS; i++) {
                exam.questions[exam.num_questions].answers[i] = strdup(strtok(NULL, ","));
                if (exam.questions[exam.num_questions].answers[i] == NULL) {
                    break;
                }
            }
            exam.questions[exam.num_questions].correct_answer = atoi(strtok(NULL, ","));
            exam.num_questions++;
        } else if (strcmp(ptr, "student") == 0) {
            exam.students[exam.num_students].id = atoi(strtok(NULL, ","));
            exam.students[exam.num_students].name = strdup(strtok(NULL, ","));
            exam.num_students++;
        }
    }

    fclose(fp);

    pthread_t threads[MAX_STUDENTS];

    for (int i = 0; i < exam.num_students; i++) {
        struct thread_data *data = malloc(sizeof(struct thread_data));
        data->exam = &exam;
        data->student_id = i;

        if (pthread_create(&threads[i], NULL, student_thread, data) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < exam.num_students; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    printf("Exam results:\n");
    for (int i = 0; i < exam.num_students; i++) {
        printf("Student %s (ID: %d) scored %d out of %d\n",
               exam.students[i].name, exam.students[i].id,
               exam.students[i].score, exam.num_questions);
    }

    return EXIT_SUCCESS;
}