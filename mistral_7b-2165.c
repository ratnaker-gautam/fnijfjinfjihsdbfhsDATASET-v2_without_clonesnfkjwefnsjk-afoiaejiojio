//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_CHAR 255

typedef struct Question {
    char question[MAX_CHAR];
    char options[MAX_OPTIONS][MAX_CHAR];
    char answer;
} Question;

Question questions[MAX_QUESTIONS];
int num_questions = 0;
int num_correct = 0;
int score = 0;
int current_question = 0;

void generate_questions() {
    FILE *fp;
    char line[MAX_CHAR];

    if ((fp = fopen("questions.txt", "r")) == NULL) {
        printf("Error: Unable to open questions file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "%s %s %s %s %s %s %s %s %c",
               questions[num_questions].question,
               questions[num_questions].options[0],
               questions[num_questions].options[1],
               questions[num_questions].options[2],
               questions[num_questions].options[3],
               questions[num_questions].options[4],
               &questions[num_questions].answer);
        num_questions++;
    }

    fclose(fp);
}

void print_question() {
    printf("%d. %s\n", current_question + 1, questions[current_question].question);

    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, questions[current_question].options[i]);
    }

    printf("Your answer: ");
    char user_answer;
    scanf("%c", &user_answer);

    if (user_answer == questions[current_question].answer) {
        printf("Correct!\n");
        num_correct++;
        score += 10;
    } else {
        printf("Incorrect. The correct answer is: %c\n", questions[current_question].answer);
    }

    printf("\n");
    current_question++;
}

int main() {
    srand(time(NULL));
    generate_questions();

    printf("Welcome to the Online Examination System!\n");

    if (num_questions == 0) {
        printf("Error: No questions found.\n");
        exit(1);
    }

    for (int i = 0; i < num_questions; i++) {
        current_question = i;
        print_question();
    }

    printf("Examination complete! Your score is %d.\n", score);

    return 0;
}