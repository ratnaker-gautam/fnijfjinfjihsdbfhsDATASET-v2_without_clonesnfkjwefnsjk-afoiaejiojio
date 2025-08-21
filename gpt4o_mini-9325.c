//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int correct_option;
} Question;

void initialize_questions(Question *q);
void display_question(Question q, int num);
int get_user_answer(int num);
void display_results(int score);

int main() {
    Question questions[MAX_QUESTIONS];
    initialize_questions(questions);

    int score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(questions[i], i + 1);
        int user_answer = get_user_answer(i + 1);
        if (user_answer == questions[i].correct_option) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was option %d.\n\n", questions[i].correct_option);
        }
    }

    display_results(score);
    return 0;
}

void initialize_questions(Question *q) {
    strcpy(q[0].question, "What is the capital of France?");
    strcpy(q[0].options[0], "1. Berlin");
    strcpy(q[0].options[1], "2. Madrid");
    strcpy(q[0].options[2], "3. Paris");
    strcpy(q[0].options[3], "4. Lisbon");
    q[0].correct_option = 3;

    strcpy(q[1].question, "Which planet is known as the Red Planet?");
    strcpy(q[1].options[0], "1. Earth");
    strcpy(q[1].options[1], "2. Mars");
    strcpy(q[1].options[2], "3. Jupiter");
    strcpy(q[1].options[3], "4. Saturn");
    q[1].correct_option = 2;

    strcpy(q[2].question, "What is the largest mammal in the world?");
    strcpy(q[2].options[0], "1. Elephant");
    strcpy(q[2].options[1], "2. Blue Whale");
    strcpy(q[2].options[2], "3. Giraffe");
    strcpy(q[2].options[3], "4. Hippopotamus");
    q[2].correct_option = 2;

    strcpy(q[3].question, "What is the smallest prime number?");
    strcpy(q[3].options[0], "1. 0");
    strcpy(q[3].options[1], "2. 1");
    strcpy(q[3].options[2], "3. 2");
    strcpy(q[3].options[3], "4. 3");
    q[3].correct_option = 3;

    strcpy(q[4].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(q[4].options[0], "1. Charles Dickens");
    strcpy(q[4].options[1], "2. Mark Twain");
    strcpy(q[4].options[2], "3. William Shakespeare");
    strcpy(q[4].options[3], "4. Leo Tolstoy");
    q[4].correct_option = 3;

    // Additional Questions
    strcpy(q[5].question, "What is the chemical symbol for water?");
    strcpy(q[5].options[0], "1. CO2");
    strcpy(q[5].options[1], "2. H2O");
    strcpy(q[5].options[2], "3. O2");
    strcpy(q[5].options[3], "4. NaCl");
    q[5].correct_option = 2;

    strcpy(q[6].question, "What is the powerhouse of the cell?");
    strcpy(q[6].options[0], "1. Nucleus");
    strcpy(q[6].options[1], "2. Mitochondria");
    strcpy(q[6].options[2], "3. Ribosome");
    strcpy(q[6].options[3], "4. Golgi Apparatus");
    q[6].correct_option = 2;

    strcpy(q[7].question, "In which year did the Titanic sink?");
    strcpy(q[7].options[0], "1. 1912");
    strcpy(q[7].options[1], "2. 1916");
    strcpy(q[7].options[2], "3. 1918");
    strcpy(q[7].options[3], "4. 1920");
    q[7].correct_option = 1;

    strcpy(q[8].question, "What is the hardest natural substance on Earth?");
    strcpy(q[8].options[0], "1. Gold");
    strcpy(q[8].options[1], "2. Iron");
    strcpy(q[8].options[2], "3. Diamond");
    strcpy(q[8].options[3], "4. Platinum");
    q[8].correct_option = 3;

    strcpy(q[9].question, "What is the main language spoken in Brazil?");
    strcpy(q[9].options[0], "1. Spanish");
    strcpy(q[9].options[1], "2. Portuguese");
    strcpy(q[9].options[2], "3. English");
    strcpy(q[9].options[3], "4. French");
    q[9].correct_option = 2;
}

void display_question(Question q, int num) {
    printf("Question %d: %s\n", num, q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%s\n", q.options[i]);
    }
}

int get_user_answer(int num) {
    int answer;
    printf("Enter the option number (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    return answer;
}

void display_results(int score) {
    printf("You scored %d out of %d\n", score, MAX_QUESTIONS);
    float percentage = (score / (float)MAX_QUESTIONS) * 100;
    printf("Your percentage: %.2f%%\n", percentage);

    if (score >= 7) {
        printf("Excellent work!\n");
    } else if (score >= 4) {
        printf("Good job! You can improve further.\n");
    } else {
        printf("Better luck next time.\n");
    }
}