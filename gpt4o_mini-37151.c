//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 2
#define BOARD_SIZE 10
#define QUESTION_SIZE 5

typedef struct {
    char name[50];
    int position;
} Player;

char questions[QUESTION_SIZE][100] = {
    "What is your idea of a perfect date?",
    "What song reminds you of me?",
    "What was your first impression of me?",
    "If you could travel anywhere with me, where would it be?",
    "What is your favorite memory of us?"
};

void initializePlayers(Player players[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Enter the name of Player %d: ", i + 1);
        fgets(players[i].name, sizeof(players[i].name), stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline character
        players[i].position = 0;
    }
}

void displayBoard(Player players[], int count) {
    printf("\nCurrent Board Position:\n");
    for (int i = 0; i < count; i++) {
        printf("%s is at position %d\n", players[i].name, players[i].position);
    }
}

char* getQuestion(int index) {
    return questions[index % QUESTION_SIZE];
}

void playGame(Player players[], int count) {
    int winner = -1;
    
    while (winner == -1) {
        for (int i = 0; i < count; i++) {
            printf("\n%s, it's your turn! Press Enter to roll the dice...\n", players[i].name);
            getchar(); // wait for user input
            
            int roll = rand() % 6 + 1; // Rolling a dice (1-6)
            printf("%s rolled a %d!\n", players[i].name, roll);
            
            players[i].position += roll;
            if (players[i].position >= BOARD_SIZE) {
                winner = i;
                break;
            }
            
            printf("%s, you landed on position %d!\n", players[i].name, players[i].position);
            printf("Now, answer this romantic question:\n\"%s\"\n", getQuestion(players[i].position));
            getchar(); // wait for user input to continue
        }
    }
    
    printf("\nCongratulations, %s! You've won the game of love!\n", players[winner].name);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Player players[MAX_PLAYERS];
    
    printf("Welcome to the Romantic Table Game!\n");
    printf("Let's embark on a journey of love...\n\n");
    
    initializePlayers(players, MAX_PLAYERS);
    
    playGame(players, MAX_PLAYERS);
    
    printf("\nThank you for playing! May your love grow ever stronger!\n");
    return 0;
}