//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char question[256];
    char options[4][100];
    int correct_option;
} QuizQuestion;

void initialize_questions(QuizQuestion questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1. Berlin");
    strcpy(questions[0].options[1], "2. Madrid");
    strcpy(questions[0].options[2], "3. Paris");
    strcpy(questions[0].options[3], "4. Rome");
    questions[0].correct_option = 2;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "1. 3");
    strcpy(questions[1].options[1], "2. 4");
    strcpy(questions[1].options[2], "3. 5");
    strcpy(questions[1].options[3], "4. 6");
    questions[1].correct_option = 1;

    strcpy(questions[2].question, "Which planet is known as the Red Planet?");
    strcpy(questions[2].options[0], "1. Earth");
    strcpy(questions[2].options[1], "2. Mars");
    strcpy(questions[2].options[2], "3. Jupiter");
    strcpy(questions[2].options[3], "4. Venus");
    questions[2].correct_option = 1;

    strcpy(questions[3].question, "What is the largest ocean on Earth?");
    strcpy(questions[3].options[0], "1. Atlantic Ocean");
    strcpy(questions[3].options[1], "2. Indian Ocean");
    strcpy(questions[3].options[2], "3. Arctic Ocean");
    strcpy(questions[3].options[3], "4. Pacific Ocean");
    questions[3].correct_option = 3;

    strcpy(questions[4].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[4].options[0], "1. Charles Dickens");
    strcpy(questions[4].options[1], "2. William Shakespeare");
    strcpy(questions[4].options[2], "3. Mark Twain");
    strcpy(questions[4].options[3], "4. Jane Austen");
    questions[4].correct_option = 1;
}

void display_question(const QuizQuestion *question) {
    printf("\n%s\n", question->question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", question->options[i]);
    }
}

int get_user_answer() {
    int answer;
    printf("Enter the option number (1-4): ");
    scanf("%d", &answer);
    
    while (answer < 1 || answer > 4) {
        printf("Invalid option. Please enter a number between 1 and 4: ");
        scanf("%d", &answer);
    }
    
    return answer - 1; // Convert to 0-index
}

void play_game() {
    QuizQuestion questions[MAX_QUESTIONS];
    initialize_questions(questions);

    char player_name[MAX_NAME_LENGTH];
    printf("Welcome to the Quiz Game!\n");
    printf("Please enter your name: ");
    scanf("%s", player_name);

    int score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(&questions[i]);
        int user_answer = get_user_answer();

        if (user_answer == questions[i].correct_option) {
            printf("Correct! Well done, %s!\n", player_name);
            score++;
        } else {
            printf("Wrong answer. The correct option was %d.\n", questions[i].correct_option + 1);
        }
    }

    printf("\nThank you for playing, %s! Your total score is: %d/%d\n", player_name, score, MAX_QUESTIONS);
}

int main() {
    play_game();
    return 0;
}