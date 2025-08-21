//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define ANSWER_LENGTH 50

typedef struct Question {
    char question[256];
    char options[4][256];
    char answer;
} Question;

void initialize_questions(Question questions[]) {
    strcpy(questions[0].question, "What is 2 + 2?");
    strcpy(questions[0].options[0], "A) 3");
    strcpy(questions[0].options[1], "B) 4");
    strcpy(questions[0].options[2], "C) 5");
    strcpy(questions[0].options[3], "D) 6");
    questions[0].answer = 'B';

    strcpy(questions[1].question, "What is 5 * 6?");
    strcpy(questions[1].options[0], "A) 30");
    strcpy(questions[1].options[1], "B) 28");
    strcpy(questions[1].options[2], "C) 25");
    strcpy(questions[1].options[3], "D) 20");
    questions[1].answer = 'A';

    strcpy(questions[2].question, "What is the square root of 16?");
    strcpy(questions[2].options[0], "A) 2");
    strcpy(questions[2].options[1], "B) 3");
    strcpy(questions[2].options[2], "C) 4");
    strcpy(questions[2].options[3], "D) 5");
    questions[2].answer = 'C';

    strcpy(questions[3].question, "If a triangle has angles of 90 and 45 degrees, what is the third angle?");
    strcpy(questions[3].options[0], "A) 45 degrees");
    strcpy(questions[3].options[1], "B) 30 degrees");
    strcpy(questions[3].options[2], "C) 60 degrees");
    strcpy(questions[3].options[3], "D) 90 degrees");
    questions[3].answer = 'A';

    strcpy(questions[4].question, "What is the value of Pi (π) approximately?");
    strcpy(questions[4].options[0], "A) 2.14");
    strcpy(questions[4].options[1], "B) 3.14");
    strcpy(questions[4].options[2], "C) 3.41");
    strcpy(questions[4].options[3], "D) 3.15");
    questions[4].answer = 'B';
}

void display_question(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", question.options[i]);
    }
}

char get_user_answer() {
    char answer;
    printf("Please enter your answer (A, B, C, D): ");
    scanf(" %c", &answer);
    return answer;
}

void calculate_results(int score, int total_questions) {
    float percentage = ((float)score / total_questions) * 100;
    printf("\n************************************\n");
    printf("Your Score: %d out of %d\n", score, total_questions);
    printf("Percentage: %.2f%%\n", percentage);
    
    if (percentage >= 80) {
        printf("Grade: A\n");
    } else if (percentage >= 60) {
        printf("Grade: B\n");
    } else if (percentage >= 40) {
        printf("Grade: C\n");
    } else {
        printf("Grade: F\n");
    }
    printf("************************************\n");
}

int main() {
    Question questions[MAX_QUESTIONS];
    int score = 0;

    initialize_questions(questions);
    
    printf("Welcome to the Online Examination System!\n\n");
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(questions[i]);
        char user_answer = get_user_answer();

        if (user_answer == questions[i].answer) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was %c)\n\n", questions[i].answer);
        }
    }

    calculate_results(score, MAX_QUESTIONS);
    
    return 0;
}