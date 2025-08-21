//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char question[100];
    char options[4][50];
    int answer; // index of the correct answer
} QuizQuestion;

QuizQuestion createQuestion(char* questionText, char* option1, char* option2, char* option3, char* option4, int correctOption) {
    QuizQuestion question;
    strcpy(question.question, questionText);
    strcpy(question.options[0], option1);
    strcpy(question.options[1], option2);
    strcpy(question.options[2], option3);
    strcpy(question.options[3], option4);
    question.answer = correctOption;
    return question;
}

void printQuestion(QuizQuestion question, int questionNumber) {
    printf("\nQuestion %d: %s\n", questionNumber, question.question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, question.options[i]);
    }
}

void takeQuiz(QuizQuestion* questions, int totalQuestions) {
    char name[MAX_NAME_LENGTH];
    int score = 0;

    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    printf("Welcome, %s! Let's start the quiz!\n", name);

    for (int i = 0; i < totalQuestions; i++) {
        printQuestion(questions[i], i + 1);
        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer - 1 == questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is: %s\n", questions[i].options[questions[i].answer]);
        }
    }

    printf("\nQuiz completed! Your score: %d out of %d\n", score, totalQuestions);

    // Save results to file
    FILE *fptr = fopen("results.txt", "a");
    if (fptr == NULL) {
        printf("Error opening results file!\n");
        exit(1);
    }
    fprintf(fptr, "Name: %s, Score: %d/%d\n", name, score, totalQuestions);
    fclose(fptr);
    printf("Your results have been saved!\n");
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS];

    // Create quiz questions
    questions[0] = createQuestion("What is the capital of France?", "Berlin", "Madrid", "Paris", "Rome", 2);
    questions[1] = createQuestion("What is 2 + 2?", "3", "4", "2", "5", 1);
    questions[2] = createQuestion("What is the largest planet in our Solar System?", "Earth", "Mars", "Jupiter", "Saturn", 2);
    questions[3] = createQuestion("Who wrote 'Hamlet'?", "Charles Dickens", "William Shakespeare", "Leo Tolstoy", "Mark Twain", 1);
    questions[4] = createQuestion("What is the boiling point of water?", "100°C", "90°C", "80°C", "70°C", 0);
    questions[5] = createQuestion("Which element has the chemical symbol 'O'?", "Osmium", "Oxygen", "Gold", "Iron", 1);
    questions[6] = createQuestion("How many continents are there?", "5", "6", "7", "8", 2);
    questions[7] = createQuestion("What is the smallest prime number?", "0", "1", "2", "3", 2);
    questions[8] = createQuestion("What year did the Titanic sink?", "1901", "1912", "1914", "1918", 1);
    questions[9] = createQuestion("What is the main language spoken in Brazil?", "Spanish", "Portuguese", "English", "French", 1);

    // Start the quiz
    takeQuiz(questions, MAX_QUESTIONS);
    return 0;
}