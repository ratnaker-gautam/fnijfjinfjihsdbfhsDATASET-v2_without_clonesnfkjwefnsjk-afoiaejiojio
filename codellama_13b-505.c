//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: dynamic
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <time.h>
    #include <stdbool.h>

    // Structures to hold information about the exam and the questions
    struct Exam {
        char name[50];
        char description[100];
        int total_questions;
        int total_time;
        int total_marks;
    };

    struct Question {
        char question[100];
        char answer[100];
        int marks;
    };

    // Function to generate a random number between a and b
    int get_random_number(int a, int b) {
        return (rand() % (b - a + 1)) + a;
    }

    // Function to shuffle an array of questions
    void shuffle_questions(struct Question *questions, int num_questions) {
        for (int i = 0; i < num_questions; i++) {
            int random_index = get_random_number(0, num_questions - 1);
            struct Question temp = questions[i];
            questions[i] = questions[random_index];
            questions[random_index] = temp;
        }
    }

    // Function to print the exam
    void print_exam(struct Exam exam) {
        printf("Exam Name: %s\n", exam.name);
        printf("Exam Description: %s\n", exam.description);
        printf("Total Questions: %d\n", exam.total_questions);
        printf("Total Time: %d minutes\n", exam.total_time);
        printf("Total Marks: %d\n", exam.total_marks);
    }

    // Function to print the questions
    void print_questions(struct Question *questions, int num_questions) {
        for (int i = 0; i < num_questions; i++) {
            printf("Question %d: %s\n", i + 1, questions[i].question);
            printf("Answer: %s\n", questions[i].answer);
            printf("Marks: %d\n", questions[i].marks);
            printf("\n");
        }
    }

    // Function to print the results
    void print_results(struct Exam exam, struct Question *questions, int num_questions, int total_marks) {
        int total_correct = 0;
        for (int i = 0; i < num_questions; i++) {
            if (questions[i].answer == "correct") {
                total_correct++;
            }
        }
        float percent_correct = (float) total_correct / num_questions * 100;
        printf("Exam Name: %s\n", exam.name);
        printf("Total Questions: %d\n", exam.total_questions);
        printf("Total Marks: %d\n", exam.total_marks);
        printf("Total Correct: %d\n", total_correct);
        printf("Percent Correct: %.2f%%\n", percent_correct);
    }

    int main() {
        struct Exam exam = {
            "Example Exam",
            "This is an example exam",
            10,
            10,
            100
        };

        struct Question questions[10] = {
            {
                "What is the capital of France?",
                "Paris",
                10
            },
            {
                "What is the capital of Japan?",
                "Tokyo",
                10
            },
            {
                "What is the capital of China?",
                "Beijing",
                10
            },
            {
                "What is the capital of Germany?",
                "Berlin",
                10
            },
            {
                "What is the capital of Italy?",
                "Rome",
                10
            },
            {
                "What is the capital of Brazil?",
                "Brasilia",
                10
            },
            {
                "What is the capital of India?",
                "New Delhi",
                10
            },
            {
                "What is the capital of Russia?",
                "Moscow",
                10
            },
            {
                "What is the capital of the United States?",
                "Washington D.C.",
                10
            },
            {
                "What is the capital of Australia?",
                "Canberra",
                10
            }
        };

        shuffle_questions(questions, 10);

        print_exam(exam);
        print_questions(questions, 10);

        // Take the exam
        for (int i = 0; i < 10; i++) {
            printf("Question %d: %s\n", i + 1, questions[i].question);
            char answer[100];
            scanf("%s", answer);
            if (strcmp(answer, questions[i].answer) == 0) {
                printf("Correct!\n");
            } else {
                printf("Incorrect.\n");
            }
            printf("\n");
        }

        print_results(exam, questions, 10, 100);

        return 0;
    }