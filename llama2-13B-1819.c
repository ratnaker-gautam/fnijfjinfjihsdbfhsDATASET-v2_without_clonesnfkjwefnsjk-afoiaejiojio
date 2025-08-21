//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

#define MAX_NAME_LENGTH 20
#define MAX_CHOICES 5

struct romantic_game {
    char name[MAX_NAME_LENGTH];
    char choice[MAX_CHOICES][20];
    int score;
};

void init_game(struct romantic_game *game) {
    strcpy(game->name, "Unknown");
    for (int i = 0; i < MAX_CHOICES; i++) {
        strcpy(game->choice[i], "None");
    }
    game->score = 0;
}

void print_game(struct romantic_game *game) {
    printf("Welcome to the Romantic Game!\n");
    printf("Your name is: %s\n", game->name);
    printf("Your choices are: \n");
    for (int i = 0; i < MAX_CHOICES; i++) {
        printf(" %s\n", game->choice[i]);
    }
    printf("Your current score is: %d\n", game->score);
}

int get_choice(struct romantic_game *game) {
    char input[20];
    printf("Please enter your choice (1-5): ");
    fgets(input, 20, stdin);
    int choice = atoi(input);
    if (choice < 1 || choice > MAX_CHOICES) {
        choice = 0;
    }
    return choice;
}

void update_score(struct romantic_game *game, int choice) {
    switch (choice) {
        case 1:
            game->score += 10;
            break;
        case 2:
            game->score += 5;
            break;
        case 3:
            game->score += 20;
            break;
        case 4:
            game->score += 30;
            break;
        case 5:
            game->score += 40;
            break;
        default:
            game->score = 0;
            break;
    }
}

int main() {
    srand(time(NULL));
    struct romantic_game game;
    init_game(&game);

    while (TRUE) {
        print_game(&game);
        int choice = get_choice(&game);
        update_score(&game, choice);

        if (game.score >= 100) {
            break;
        }
    }

    printf("Congratulations, you scored %d points!\n", game.score);
    return 0;
}