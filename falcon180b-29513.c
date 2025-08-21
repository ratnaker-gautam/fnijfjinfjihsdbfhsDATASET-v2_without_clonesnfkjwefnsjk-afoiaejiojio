//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct card {
    char letter;
    int number;
    int marked;
};

void create_cards(struct card *cards) {
    for (int i = 0; i < 25; i++) {
        cards[i].letter = 'B' + i;
        cards[i].number = i + 1;
        cards[i].marked = 0;
    }
}

void print_card(struct card card) {
    printf("Letter: %c\nNumber: %d\n", card.letter, card.number);
}

int get_user_input(void) {
    char input[3];
    printf("Enter a letter or number: ");
    scanf("%s", input);
    return input[0];
}

int main(void) {
    struct card cards[25];
    create_cards(cards);
    srand(time(NULL));
    int current_card = rand() % 25;
    while (1) {
        system("clear");
        printf("BINGO\n");
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                printf(" ");
            }
            printf("\n");
        }
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (i == 2 && j == 2) {
                    printf("FREE\n");
                } else {
                    print_card(cards[current_card]);
                    current_card = (current_card + 1) % 25;
                }
            }
            printf("\n");
        }
        int user_input = get_user_input();
        if (user_input == 'B' || user_input == 'I' || user_input == 'N' || user_input == 'G' || user_input == 'O') {
            for (int i = 0; i < 25; i++) {
                if (cards[i].letter == user_input || cards[i].number == user_input) {
                    cards[i].marked = 1;
                }
            }
        } else if (user_input == 'F') {
            for (int i = 0; i < 25; i++) {
                cards[i].marked = 0;
            }
        } else {
            printf("Invalid input\n");
        }
    }
    return 0;
}