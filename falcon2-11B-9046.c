//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int value;
    struct node* next;
} node;

node* head = NULL;

int main() {
    int num_cards = 10;
    int card[num_cards];
    int correct_card = 0;
    int correct_guess = 0;
    int guess;

    for (int i = 0; i < num_cards; i++) {
        card[i] = rand() % 100;
    }

    for (int i = 0; i < num_cards; i++) {
        node* temp = (node*)malloc(sizeof(node));
        temp->value = card[i];
        temp->next = head;
        head = temp;
    }

    while (correct_guess < num_cards) {
        printf("Enter a number between 0 and %d: ", num_cards);
        scanf("%d", &guess);

        node* current = head;

        while (current!= NULL) {
            if (current->value == guess) {
                correct_card++;
                correct_guess++;
                break;
            }
            current = current->next;
        }

        if (correct_guess == num_cards) {
            printf("Congratulations! You won the game!\n");
            break;
        }

        printf("Incorrect guess. Try again.\n");
    }

    for (int i = 0; i < num_cards; i++) {
        node* temp = head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        free(temp);
    }

    return 0;
}