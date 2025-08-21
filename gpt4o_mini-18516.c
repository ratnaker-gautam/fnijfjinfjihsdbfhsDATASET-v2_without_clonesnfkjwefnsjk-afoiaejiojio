//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int answer;
} Question;

Question quiz[MAX_QUESTIONS];
int total_questions = 0;

void add_question(const char *question_text, const char *options[], int answer) {
    if (total_questions < MAX_QUESTIONS) {
        strcpy(quiz[total_questions].question, question_text);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(quiz[total_questions].options[i], options[i]);
        }
        quiz[total_questions].answer = answer;
        total_questions++;
    }
}

void display_question(int index) {
    printf("Q%d: %s\n", index + 1, quiz[index].question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("   %c. %s\n", 'A' + i, quiz[index].options[i]);
    }
}

int get_user_answer() {
    char selection;
    printf("Enter your answer (A/B/C/D): ");
    scanf(" %c", &selection);
    return selection - 'A';  // Convert char to index
}

void administer_exam() {
    int score = 0;

    for (int i = 0; i < total_questions; i++) {
        display_question(i);
        int user_answer = get_user_answer();
        if (user_answer == quiz[i].answer) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer was %c.\n\n", 'A' + quiz[i].answer);
        }
    }

    printf("You scored %d out of %d.\n", score, total_questions);
}

void initialize_quiz() {
    const char *options1[] = {"C", "C++", "Java", "Python"};
    add_question("Which of the following is not an OOP language?", options1, 0);

    const char *options2[] = {"8", "16", "24", "32"};
    add_question("How many bits are in a byte?", options2, 0);

    const char *options3[] = {"HTML", "CSS", "JS", "PHP"};
    add_question("Which is not a programming language?", options3, 0);

    const char *options4[] = {"int", "float", "bool", "string"};
    add_question("Which of the following is a valid data type?", options4, 0);

    const char *options5[] = {"for", "while", "if", "loop"};
    add_question("Which is not a looping statement?", options5, 3);

    const char *options6[] = {"&&", "||", "==", "<>"};
    add_question("Which operator is used for logical AND?", options6, 0);

    const char *options7[] = {"Array", "HashMap", "Set", "None"};
    add_question("Which of the following is not a data type?", options7, 3);

    const char *options8[] = {"GET", "POST", "SUBMIT", "DELETE"};
    add_question("Which HTTP method is used to retrieve data?", options8, 0);

    const char *options9[] = {"print()", "printf()", "console.log()", "echo()"};
    add_question("Which function is used to print in C?", options9, 1);

    const char *options10[] = {"Python", "Java", "C#", "Pascal"};
    add_question("Which language is known for its simplicity?", options10, 0);
}

int main() {
    printf("Welcome to the Online Examination System!\n");
    initialize_quiz();
    administer_exam();
    return 0;
}