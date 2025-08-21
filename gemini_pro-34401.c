//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

struct question {
    char *question;
    int correct_answer;
    int num_answers;
    char **answers;
};

struct exam {
    char *name;
    int num_questions;
    struct question *questions;
};

void shuffle_questions(struct exam *exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        int j = rand() % exam->num_questions;
        struct question temp = exam->questions[i];
        exam->questions[i] = exam->questions[j];
        exam->questions[j] = temp;
    }
}

void shuffle_answers(struct question *question) {
    for (int i = 0; i < question->num_answers; i++) {
        int j = rand() % question->num_answers;
        char *temp = question->answers[i];
        question->answers[i] = question->answers[j];
        question->answers[j] = temp;
    }
}

void print_question(struct question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < question.num_answers; i++) {
        printf("%d. %s\n", i + 1, question.answers[i]);
    }
}

int get_answer(struct question question) {
    int answer;
    printf("Enter your answer: ");
    scanf("%d", &answer);
    return answer;
}

int grade_exam(struct exam exam) {
    int score = 0;
    for (int i = 0; i < exam.num_questions; i++) {
        int answer = get_answer(exam.questions[i]);
        if (answer == exam.questions[i].correct_answer) {
            score++;
        }
    }
    return score;
}

int main() {
    srand(time(NULL));

    struct question question1 = {
        "What is the capital of France?",
        1,
        4,
        (char *[]) {"Paris", "London", "Rome", "Madrid"}
    };

    struct question question2 = {
        "What is the largest ocean in the world?",
        3,
        4,
        (char *[]) {"Atlantic Ocean", "Pacific Ocean", "Indian Ocean", "Arctic Ocean"}
    };

    struct question question3 = {
        "What is the chemical symbol for gold?",
        0,
        4,
        (char *[]) {"Au", "Ag", "Cu", "Fe"}
    };

    struct exam exam = {
        "Basic Knowledge Exam",
        3,
        (struct question []) {question1, question2, question3}
    };

    shuffle_questions(&exam);
    for (int i = 0; i < exam.num_questions; i++) {
        shuffle_answers(&exam.questions[i]);
        print_question(exam.questions[i]);
    }

    int score = grade_exam(exam);
    printf("Your score is %d out of %d\n", score, exam.num_questions);

    return 0;
}