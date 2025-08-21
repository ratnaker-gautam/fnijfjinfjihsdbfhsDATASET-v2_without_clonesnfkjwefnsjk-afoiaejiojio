//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correctAnswer; // Storing the index of the correct answer
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Participant;

void displayQuestion(Question *q, int questionNumber);
int getAnswer();
void saveResults(Participant participant);

int main() {
    Question questions[MAX_QUESTIONS];
    Participant participant;
    int totalQuestions = 5; // Number of questions in the exam
    participant.score = 0;

    // Sample questions
    strcpy(questions[0].question, "What is the largest planet in our Solar System?");
    strcpy(questions[0].options[0], "Earth");
    strcpy(questions[0].options[1], "Jupiter");
    strcpy(questions[0].options[2], "Mars");
    strcpy(questions[0].options[3], "Venus");
    questions[0].correctAnswer = 1;

    strcpy(questions[1].question, "Which element has the chemical symbol 'O'?");
    strcpy(questions[1].options[0], "Gold");
    strcpy(questions[1].options[1], "Oxygen");
    strcpy(questions[1].options[2], "Helium");
    strcpy(questions[1].options[3], "Silver");
    questions[1].correctAnswer = 1;

    strcpy(questions[2].question, "What is the capital of France?");
    strcpy(questions[2].options[0], "Berlin");
    strcpy(questions[2].options[1], "Madrid");
    strcpy(questions[2].options[2], "Paris");
    strcpy(questions[2].options[3], "Rome");
    questions[2].correctAnswer = 2;

    strcpy(questions[3].question, "What is the freezing point of water?");
    strcpy(questions[3].options[0], "0 degrees Celsius");
    strcpy(questions[3].options[1], "32 degrees Fahrenheit");
    strcpy(questions[3].options[2], "100 degrees Celsius");
    strcpy(questions[3].options[3], "212 degrees Fahrenheit");
    questions[3].correctAnswer = 0;

    strcpy(questions[4].question, "How many continents are there on Earth?");
    strcpy(questions[4].options[0], "5");
    strcpy(questions[4].options[1], "6");
    strcpy(questions[4].options[2], "7");
    strcpy(questions[4].options[3], "8");
    questions[4].correctAnswer = 2;

    printf("Welcome to the Online Examination System!\n");
    printf("Please enter your name: ");
    fgets(participant.name, MAX_NAME_LENGTH, stdin);
    participant.name[strcspn(participant.name, "\n")] = 0; // Remove newline character

    for (int i = 0; i < totalQuestions; i++) {
        displayQuestion(&questions[i], i + 1);
        int answer = getAnswer();

        if (answer == questions[i].correctAnswer) {
            printf("Correct answer!\n");
            participant.score++;
        } else {
            printf("Wrong answer. The correct answer was: %s\n", questions[i].options[questions[i].correctAnswer]);
        }
    }

    printf("Exam finished! Your score is: %d out of %d\n", participant.score, totalQuestions);
    saveResults(participant);
    
    return 0;
}

void displayQuestion(Question *q, int questionNumber) {
    printf("\nQuestion %d: %s\n", questionNumber, q->question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        if (strlen(q->options[i]) > 0) { // Only display non-empty options
            printf("%d. %s\n", i, q->options[i]);
        }
    }
}

int getAnswer() {
    int answer;
    printf("Your answer (0-%d): ", MAX_OPTIONS - 1);
    scanf("%d", &answer);
    while (answer < 0 || answer >= MAX_OPTIONS) {
        printf("Invalid answer, please enter a number between 0 and %d: ", MAX_OPTIONS - 1);
        scanf("%d", &answer);
    }
    return answer;
}

void saveResults(Participant participant) {
    FILE *file = fopen("results.txt", "a");
    if (file == NULL) {
        printf("Error saving results.\n");
        return;
    }
    fprintf(file, "Participant Name: %s, Score: %d\n", participant.name, participant.score);
    fclose(file);
    printf("Results saved to results.txt\n");
}