//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correct_answer_index;
} QuizQuestion;

void display_question(QuizQuestion q) {
    printf("\n%s\n", q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

int get_user_answer() {
    int answer;
    printf("Your answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    return answer - 1; // Convert to 0-based index
}

void start_quiz(QuizQuestion questions[], int num_questions) {
    int score = 0;

    printf("Welcome to the C Quiz Game!\n");
    for (int i = 0; i < num_questions; i++) {
        display_question(questions[i]);
        int answer = get_user_answer();

        if (answer < 0 || answer >= MAX_OPTIONS) {
            printf("Invalid answer. Please try again.\n");
            i--; // Repeat the question
            continue;
        }

        if (answer == questions[i].correct_answer_index) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was option %d: %s\n",
                   questions[i].correct_answer_index + 1,
                   questions[i].options[questions[i].correct_answer_index]);
        }
    }

    printf("\nYour final score: %d out of %d\n", score, num_questions);
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS] = {
        {
            "What is the main entry point of a C program?",
            {"main()", "start()", "begin()", "program()"},
            0
        },
        {
            "Which of the following is a C data type?",
            {"int", "float", "char", "All of the above"},
            3
        },
        {
            "What does a 'for' loop do?",
            {"Repeats code block multiple times", "Defines a function", 
             "Creates a variable", "Stops the program"},
            0
        },
        {
            "What symbol is used to comment code in C?",
            {"//", "#", "/*", "// and /*"},
            3
        },
        {
            "Which library is required for using printf?",
            {"<stdlib.h>", "<stdio.h>", "<string.h>", "<math.h>"},
            1
        },
        {
            "What does 'printf' return?",
            {"void", "int", "char", "float"},
            1
        },
        {
            "Which of the following is a correct loop in C?",
            {"while(1)", "for(i=0;i<10;i++)", "do{...}while(condition)", 
             "All of the above"},
            3
        },
        {
            "How do you declare an integer array of size 10?",
            {"int array[10]", "int array(10)", "array int[10]", "int[10] array"},
            0
        },
        {
            "What keyword is used to define a function?",
            {"func", "define", "void", "function"},
            2
        },
        {
            "Which one is not a logical operator in C?",
            {"&&", "||", "!", "&"},
            3
        }
    };

    start_quiz(questions, MAX_QUESTIONS);
    return 0;
}