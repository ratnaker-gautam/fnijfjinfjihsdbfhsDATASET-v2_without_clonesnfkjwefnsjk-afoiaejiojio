//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100

// function to generate random numbers
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// function to print bingo cards
void print_card(int card[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        printf("%d ", card[i]);
    }
    printf("\n");
}

// function to generate bingo cards
void generate_cards(int card[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        card[i] = rand_num(1, 100);
    }
}

// function to check if a card has won
int check_win(int card[MAX_CARDS], int num) {
    for (int i = 0; i < MAX_CARDS; i++) {
        if (card[i] == num) {
            return 1;
        }
    }
    return 0;
}

// function to play bingo
void play_bingo(int card[MAX_CARDS]) {
    int num;
    int win = 0;
    while (win == 0) {
        num = rand_num(1, 100);
        printf("Number called: %d\n", num);
        if (check_win(card, num)) {
            printf("Bingo!\n");
            win = 1;
        }
    }
}

int main() {
    int card[MAX_CARDS];
    generate_cards(card);
    printf("Your bingo card:\n");
    print_card(card);
    play_bingo(card);
    return 0;
}