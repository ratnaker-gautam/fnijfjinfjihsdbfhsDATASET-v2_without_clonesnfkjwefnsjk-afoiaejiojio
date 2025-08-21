//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10
#define MIN_NUMBER 1
#define MAX_NUMBER 100

typedef struct {
    int number;
    char name[20];
} player;

player players[TABLE_SIZE];
int computer_number;
int guess;
int round;

void initialize() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        players[i].number = -1;
        players[i].name[0] = '\0';
    }
    computer_number = (rand() % (MAX_NUMBER - MIN_NUMBER + 1)) + MIN_NUMBER;
    round = 1;
}

void print_table() {
    int i;
    printf("\n=============== GUESS THE NUMBER ================\n");
    printf("Round | Name          | Guess | Result\n");
    printf("-------------------------------------------------\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        printf("%2d | %-10s |     | \n", round, players[i].name);
    }
}

void add_player(char name[]) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        if (players[i].number == -1) {
            strcpy(players[i].name, name);
            players[i].number = round;
            break;
        }
    }
    if (i == TABLE_SIZE) {
        printf("\nSorry, the table is full.\n");
    }
}

void play() {
    int i;
    while (1) {
        print_table();
        printf("\nPlayer %d, enter your name: ", round);
        char name[20];
        scanf("%s", name);
        add_player(name);
        printf("Player %d, enter your guess: ", round);
        scanf("%d", &guess);
        if (guess < MIN_NUMBER || guess > MAX_NUMBER) {
            printf("Invalid guess! Please enter a number between %d and %d.\n", MIN_NUMBER, MAX_NUMBER);
            continue;
        }
        printf("\nPlayer %d, your guess is %s.\n", round, (guess < computer_number) ? "too low" : "too high");
        round++;
        if (round > TABLE_SIZE) {
            printf("\nThe game is over. The computer number was %d.\n", computer_number);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize();
    play();
    return 0;
}