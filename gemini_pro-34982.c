//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of players
#define NUM_PLAYERS 2

// Define the number of questions
#define NUM_QUESTIONS 10

// Define the maximum number of characters in a player's name
#define MAX_NAME_LENGTH 20

// Define the maximum number of characters in a question
#define MAX_QUESTION_LENGTH 100

// Define the maximum number of characters in an answer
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

// Define the array of players
Player players[NUM_PLAYERS];

// Define the array of questions
Question questions[NUM_QUESTIONS];

// Initialize the players
void initialize_players() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
    }
}

// Initialize the questions
void initialize_questions() {
    strcpy(questions[0].question, "What is the atomic number of hydrogen?");
    strcpy(questions[0].answer, "1");
    strcpy(questions[1].question, "What is the symbol for sodium?");
    strcpy(questions[1].answer, "Na");
    strcpy(questions[2].question, "What is the name of the element with the atomic number 17?");
    strcpy(questions[2].answer, "Chlorine");
    strcpy(questions[3].question, "What is the heaviest element in the periodic table?");
    strcpy(questions[3].answer, "Oganesson");
    strcpy(questions[4].question, "What is the lightest element in the periodic table?");
    strcpy(questions[4].answer, "Hydrogen");
    strcpy(questions[5].question, "What is the most abundant element in the universe?");
    strcpy(questions[5].answer, "Hydrogen");
    strcpy(questions[6].question, "What is the name of the element used in pencils?");
    strcpy(questions[6].answer, "Graphite");
    strcpy(questions[7].question, "What is the name of the element used in gold jewelry?");
    strcpy(questions[7].answer, "Gold");
    strcpy(questions[8].question, "What is the name of the element used in stainless steel?");
    strcpy(questions[8].answer, "Iron");
    strcpy(questions[9].question, "What is the name of the element used in computer chips?");
    strcpy(questions[9].answer, "Silicon");
}

// Get the player's name
void get_player_name(Player *player) {
    printf("Enter your name: ");
    scanf("%s", player->name);
}

// Ask the player a question
void ask_question(Player *player, Question *question) {
    printf("%s, %s\n", player->name, question->question);
    char answer[MAX_ANSWER_LENGTH];
    scanf("%s", answer);
    if (strcmp(answer, question->answer) == 0) {
        player->score++;
    }
}

// Print the results of the quiz
void print_results() {
    printf("Results:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

// Main function
int main() {
    // Initialize the players and questions
    initialize_players();
    initialize_questions();

    // Get the player's names
    for (int i = 0; i < NUM_PLAYERS; i++) {
        get_player_name(&players[i]);
    }

    // Ask the players the questions
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        for (int j = 0; j < NUM_PLAYERS; j++) {
            ask_question(&players[j], &questions[i]);
        }
    }

    // Print the results of the quiz
    print_results();

    return 0;
}