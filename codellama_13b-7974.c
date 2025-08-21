//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: synchronous
/*
 * Bingo Simulator Synchronous Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 10
#define MAX_NUMBERS 25

// Structure to represent a bingo card
struct card {
    int numbers[MAX_NUMBERS];
    int num_numbers;
};

// Function to shuffle an array
void shuffle(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int j = i + rand() / (RAND_MAX / (n - i) + 1);
        int temp = arr[j];
        arr[j] = arr[i];
        arr[i] = temp;
    }
}

// Function to print a card
void print_card(struct card *card) {
    for (int i = 0; i < card->num_numbers; i++) {
        printf("%d\n", card->numbers[i]);
    }
}

// Function to check if a number is on a card
int check_number(struct card *card, int number) {
    for (int i = 0; i < card->num_numbers; i++) {
        if (card->numbers[i] == number) {
            return 1;
        }
    }
    return 0;
}

// Function to play a game of bingo
void play_bingo(struct card *cards, int num_cards) {
    // Shuffle the numbers
    int numbers[MAX_NUMBERS];
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = i + 1;
    }
    shuffle(numbers, MAX_NUMBERS);

    // Print the cards
    for (int i = 0; i < num_cards; i++) {
        print_card(cards + i);
    }

    // Play the game
    for (int i = 0; i < MAX_NUMBERS; i++) {
        int number = numbers[i];
        for (int j = 0; j < num_cards; j++) {
            if (check_number(cards + j, number)) {
                printf("Bingo! Player %d has %d\n", j + 1, number);
            }
        }
    }
}

int main() {
    // Initialize the cards
    struct card cards[MAX_CARDS];
    for (int i = 0; i < MAX_CARDS; i++) {
        cards[i].num_numbers = 5;
        for (int j = 0; j < cards[i].num_numbers; j++) {
            cards[i].numbers[j] = j + 1;
        }
    }

    // Play the game
    play_bingo(cards, MAX_CARDS);

    return 0;
}