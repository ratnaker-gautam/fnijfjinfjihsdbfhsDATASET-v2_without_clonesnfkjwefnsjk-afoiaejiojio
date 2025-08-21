//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

typedef struct {
    char* question;
    char* options[5];
    char* answer;
} Question;

typedef struct {
    char* name;
    char* email;
    int age;
    int score;
} Student;

int main() {
    int num_students = 10;
    Student students[num_students];

    // Populate students array with random data
    srand(time(NULL));
    for (int i = 0; i < num_students; i++) {
        students[i].name = (char*) malloc(sizeof(char) * 20);
        students[i].email = (char*) malloc(sizeof(char) * 20);
        students[i].age = rand() % 100 + 18;
        students[i].score = rand() % 100 + 50;
        sprintf(students[i].name, "Student %d", i + 1);
        sprintf(students[i].email, "student%d@example.com", i + 1);
    }

    // Print students data
    for (int i = 0; i < num_students; i++) {
        printf("Name: %s\n", students[i].name);
        printf("Email: %s\n", students[i].email);
        printf("Age: %d\n", students[i].age);
        printf("Score: %d\n\n", students[i].score);
    }

    // Define questions
    Question questions[] = {
        {"What is the capital of France?", {"Paris", "London", "Berlin", "Madrid"}, "Paris"},
        {"What is the largest country in the world?", {"Russia", "China", "Canada", "USA"}, "Russia"},
        {"What is the tallest mountain in the world?", {"Mount Everest", "K2", "Mount Kilimanjaro", "Aconcagua"}, "Mount Everest"},
        {"What is the shortest mountain in the world?", {"Mount Everest", "K2", "Mount Kilimanjaro", "Aconcagua"}, "Mount Everest"},
        {"What is the most populous country in the world?", {"China", "India", "USA", "Indonesia"}, "China"}
    };

    // Define answer choices
    char answer_choices[] = "ABCDE";

    // Define score for each question
    int score[] = {10, 10, 10, 10, 10};

    // Start time
    struct timeval start, end;
    gettimeofday(&start, NULL);

    // Loop through questions and answer choices
    for (int i = 0; i < sizeof(questions) / sizeof(Question); i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        printf("Options:\n");
        for (int j = 0; j < sizeof(questions[i].options) / sizeof(char*); j++) {
            printf("%s. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Answer: %s\n\n", questions[i].answer);
        printf("Enter your answer (A, B, C, D, or E): ");
        scanf("%s", answer_choices);
        printf("Correct answer: %s\n\n", questions[i].answer);
        printf("Score: %d/%d\n\n", score[i], score[i]);
    }

    // End time
    gettimeofday(&end, NULL);
    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Time elapsed: %.2f seconds\n\n", elapsed_time);

    // Print final scores
    for (int i = 0; i < num_students; i++) {
        int score_sum = 0;
        for (int j = 0; j < sizeof(questions) / sizeof(Question); j++) {
            if (strcmp(students[i].score, answer_choices) == 0) {
                score_sum += score[j];
            }
        }
        printf("Student %d: %s - Score: %d/%d\n\n", i + 1, students[i].name, score_sum, score[0]);
    }

    return 0;
}