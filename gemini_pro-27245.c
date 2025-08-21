//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of players
#define NUM_PLAYERS 2

// Define the number of questions
#define NUM_QUESTIONS 10

// Define the maximum length of a player's name
#define MAX_NAME_LENGTH 20

// Define the maximum length of a question
#define MAX_QUESTION_LENGTH 100

// Define the maximum length of an answer
#define MAX_ANSWER_LENGTH 20

// Define the structure of a player
typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

// Define the structure of a question
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char answer[MAX_ANSWER_LENGTH];
} Question;

// Create an array of players
Player players[NUM_PLAYERS];

// Create an array of questions
Question questions[NUM_QUESTIONS];

// Initialize the players
void init_players() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        players[i].score = 0;
    }
}

// Initialize the questions
void init_questions() {
    strcpy(questions[0].question, "What is the atomic number of hydrogen?");
    strcpy(questions[0].answer, "1");
    strcpy(questions[1].question, "What is the chemical symbol of gold?");
    strcpy(questions[1].answer, "Au");
    strcpy(questions[2].question, "What is the molecular weight of water?");
    strcpy(questions[2].answer, "18");
    strcpy(questions[3].question, "What is the boiling point of water in Celsius?");
    strcpy(questions[3].answer, "100");
    strcpy(questions[4].question, "What is the freezing point of water in Celsius?");
    strcpy(questions[4].answer, "0");
    strcpy(questions[5].question, "What is the chemical formula for sodium chloride?");
    strcpy(questions[5].answer, "NaCl");
    strcpy(questions[6].question, "What is the name of the element with the atomic number 17?");
    strcpy(questions[6].answer, "Chlorine");
    strcpy(questions[7].question, "What is the name of the element with the chemical symbol Fe?");
    strcpy(questions[7].answer, "Iron");
    strcpy(questions[8].question, "What is the name of the element with the molecular weight 40?");
    strcpy(questions[8].answer, "Calcium");
    strcpy(questions[9].question, "What is the name of the element with the boiling point 357 degrees Celsius?");
    strcpy(questions[9].answer, "Mercury");
}

// Play the game
void play_game() {
    // Initialize the players and questions
    init_players();
    init_questions();

    // Get the player's names
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", players[i].name);
    }

    // Loop through the questions
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        // Ask the question
        printf("Question %d: %s\n", i + 1, questions[i].question);

        // Get the answers from the players
        for (int j = 0; j < NUM_PLAYERS; j++) {
            char answer[MAX_ANSWER_LENGTH];
            printf("Player %s, enter your answer: ", players[j].name);
            scanf("%s", answer);

            // Check if the answer is correct
            if (strcmp(answer, questions[i].answer) == 0) {
                // Increment the player's score
                players[j].score++;
            }
        }
    }

    // Print the results
    printf("The results are:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }
}

// Main function
int main() {
    // Play the game
    play_game();

    return 0;
}