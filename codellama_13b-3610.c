//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define NUM_CARDS 5
    #define NUM_SQUARES 25

    typedef struct {
        int number;
        char marked;
    } Square;

    typedef struct {
        Square squares[NUM_SQUARES];
        int num_squares;
    } Card;

    void create_cards(Card cards[], int num_cards) {
        for (int i = 0; i < num_cards; i++) {
            for (int j = 0; j < NUM_SQUARES; j++) {
                cards[i].squares[j].number = j + 1;
                cards[i].squares[j].marked = 0;
            }
        }
    }

    void shuffle_cards(Card cards[], int num_cards) {
        for (int i = 0; i < num_cards; i++) {
            int j = rand() % NUM_SQUARES;
            int k = rand() % NUM_SQUARES;
            Square temp = cards[i].squares[j];
            cards[i].squares[j] = cards[i].squares[k];
            cards[i].squares[k] = temp;
        }
    }

    void print_cards(Card cards[], int num_cards) {
        for (int i = 0; i < num_cards; i++) {
            for (int j = 0; j < NUM_SQUARES; j++) {
                if (cards[i].squares[j].marked) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    int main() {
        srand(time(NULL));

        Card cards[NUM_CARDS];
        create_cards(cards, NUM_CARDS);
        shuffle_cards(cards, NUM_CARDS);

        print_cards(cards, NUM_CARDS);

        return 0;
    }