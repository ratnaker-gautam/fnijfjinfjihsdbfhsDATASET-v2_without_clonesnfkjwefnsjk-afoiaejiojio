//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// function to generate random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// function to print bingo card
void print_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// function to check if a line is won
int check_line(int card[5][5], int line) {
    for (int i = 0; i < 5; i++) {
        if (card[i][line]!= 0) {
            return 1;
        }
    }
    return 0;
}

// function to check if two lines are won
int check_diagonal(int card[5][5]) {
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += card[i][i];
        sum += card[i][4 - i];
    }
    return sum == 10;
}

// function to check if all lines are won
int check_win(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        if (!check_line(card, i)) {
            return 0;
        }
    }
    return check_diagonal(card);
}

// function to play bingo game
void play_game(int card[5][5]) {
    int player_won = 0;
    srand(time(NULL));
    while (!player_won) {
        int num = rand_num(1, 75);
        printf("Number called: %d\n", num);
        int row = rand_num(0, 4);
        int col = rand_num(0, 4);
        if (card[row][col] == 0) {
            card[row][col] = num;
            print_card(card);
        }
        player_won = check_win(card);
    }
    printf("Congratulations, you won!\n");
}

int main() {
    int card[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand_num(1, 75);
        }
    }
    printf("Your bingo card:\n");
    print_card(card);
    play_game(card);
    return 0;
}