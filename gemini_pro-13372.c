//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct question {
    char *question;
    char **options;
    int num_options;
    int correct_option;
} question;

typedef struct test {
    char *name;
    question *questions;
    int num_questions;
} test;

test *create_test(char *name, int num_questions) {
    test *t = malloc(sizeof(test));
    t->name = name;
    t->questions = malloc(sizeof(question) * num_questions);
    t->num_questions = num_questions;
    return t;
}

void add_question(test *t, question q) {
    t->questions[t->num_questions++] = q;
}

void take_test(test *t) {
    int score = 0;
    for (int i = 0; i < t->num_questions; i++) {
        question q = t->questions[i];
        printf("%s\n", q.question);
        for (int j = 0; j < q.num_options; j++) {
            printf("%d. %s\n", j + 1, q.options[j]);
        }
        int answer;
        scanf("%d", &answer);
        if (answer == q.correct_option) {
            score++;
        }
    }
    printf("Your score is %d/%d\n", score, t->num_questions);
}

int main() {
    test *t = create_test("C Online Examination System", 10);
    add_question(t, (question) {
        .question = "What is the output of the following C code?\n\nint main() {\n    int a = 10;\n    int *p = &a;\n    printf(\"%d\", *p);\n    return 0;\n}",
        .options = (char *[]) {"10", "1", "Error", "Segmentation fault"},
        .num_options = 4,
        .correct_option = 0
    });
    add_question(t, (question) {
        .question = "Which of the following is not a valid data type in C?",
        .options = (char *[]) {"int", "float", "double", "string"},
        .num_options = 4,
        .correct_option = 3
    });
    add_question(t, (question) {
        .question = "What is the purpose of the 'break' statement in a switch case?",
        .options = (char *[]) {"To terminate the switch case", "To continue to the next case", "To skip the current case", "To return from the switch case"},
        .num_options = 4,
        .correct_option = 0
    });
    add_question(t, (question) {
        .question = "What is the difference between a pointer and an array?",
        .options = (char *[]) {"A pointer stores the address of a variable, while an array stores the values of multiple variables", "An array stores the address of a variable, while a pointer stores the values of multiple variables", "A pointer and an array are the same thing", "There is no difference between a pointer and an array"},
        .num_options = 4,
        .correct_option = 0
    });
    add_question(t, (question) {
        .question = "What is the output of the following C code?\n\nint main() {\n    char *s = \"Hello\";\n    s[0] = 'H';\n    printf(\"%s\", s);\n    return 0;\n}",
        .options = (char *[]) {"Hello", "HELLO", "hELLO", "Error"},
        .num_options = 4,
        .correct_option = 2
    });
    add_question(t, (question) {
        .question = "Which of the following is a valid format specifier for printing a floating-point number in C?",
        .options = (char *[]) {"%d", "%f", "%lf", "%s"},
        .num_options = 4,
        .correct_option = 1
    });
    add_question(t, (question) {
        .question = "What is the purpose of the 'continue' statement in a loop?",
        .options = (char *[]) {"To terminate the loop", "To continue to the next iteration of the loop", "To skip the current iteration of the loop", "To return from the loop"},
        .num_options = 4,
        .correct_option = 1
    });
    add_question(t, (question) {
        .question = "What is the difference between a structure and a union?",
        .options = (char *[]) {"A structure is a collection of related data items, while a union is a collection of unrelated data items", "A union is a collection of related data items, while a structure is a collection of unrelated data items", "A structure and a union are the same thing", "There is no difference between a structure and a union"},
        .num_options = 4,
        .correct_option = 0
    });
    add_question(t, (question) {
        .question = "What is the output of the following C code?\n\nint main() {\n    int a = 10, b = 20, c = 30;\n    int *p = &a, *q = &b, *r = &c;\n    printf(\"%d %d %d\", *p + *q + *r, **&p, *&*&r);\n    return 0;\n}",
        .options = (char *[]) {"60 10 30", "60 20 10", "70 10 20", "70 20 30"},
        .num_options = 4,
        .correct_option = 0
    });
    add_question(t, (question) {
        .question = "Which of the following is a valid storage class specifier in C?",
        .options = (char *[]) {"auto", "static", "register", "all of the above"},
        .num_options = 4,
        .correct_option = 3
    });
    take_test(t);
    return 0;
}