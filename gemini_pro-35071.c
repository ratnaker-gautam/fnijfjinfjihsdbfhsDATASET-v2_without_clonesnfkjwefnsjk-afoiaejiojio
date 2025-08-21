//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store questions and answers
typedef struct {
    char question[1024];
    char options[4][256];
    int answer;
} Question;

// Function to load questions from a file
int loadQuestions(const char *filename, Question *questions, int maxQuestions) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }

    int numQuestions = 0;
    while (!feof(fp) && numQuestions < maxQuestions) {
        fgets(questions[numQuestions].question, sizeof(questions[numQuestions].question), fp);
        for (int i = 0; i < 4; i++) {
            fgets(questions[numQuestions].options[i], sizeof(questions[numQuestions].options[i]), fp);
        }
        fscanf(fp, "%d", &questions[numQuestions].answer);
        numQuestions++;
    }

    fclose(fp);

    return numQuestions;
}

// Function to take a test
int takeTest(Question *questions, int numQuestions) {
    int score = 0;

    for (int i = 0; i < numQuestions; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }

        int answer;
        scanf("%d", &answer);

        if (answer == questions[i].answer) {
            score++;
        }
    }

    return score;
}

// Main function
int main() {
    // Load questions from file
    const char *filename = "questions.txt";
    Question questions[100];
    int numQuestions = loadQuestions(filename, questions, 100);

    // Take test
    int score = takeTest(questions, numQuestions);

    // Display score
    printf("Your score is %d\n", score);

    return 0;
}