//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4

typedef struct Pair {
    int first;
    int second;
} Pair;

typedef struct Node {
    Pair pair;
    struct Node *next;
} Node;

void addPairToBoard(Node **head, Pair pair) {
    Node *new_node = malloc(sizeof(Node));
    new_node->pair = pair;
    new_node->next = *head;
    *head = new_node;
}

void shufflePairs(Pair *pairs, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        int j = rand() % (size - i);
        Pair temp = pairs[i];
        pairs[i] = pairs[j];
        pairs[j] = temp;
    }
}

bool checkPair(Pair pair, Node *head) {
    while (head != NULL) {
        if (head->pair.first == pair.first && head->pair.second == pair.second) {
            return true;
        }
        head = head->next;
    }
    return false;
}

void printBoard(Pair *pairs, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%2d ", pairs[i * size + j].first);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Generate pairs
    Pair pairs[SIZE * SIZE];
    for (int i = 0; i < SIZE * SIZE / 2; i++) {
        pairs[2 * i].first = i;
        pairs[2 * i + 1].first = i;
    }

    // Shuffle pairs
    shufflePairs(pairs, SIZE * SIZE);

    // Create board
    Node *head = NULL;
    for (int i = 0; i < SIZE * SIZE; i++) {
        addPairToBoard(&head, pairs[i]);
    }

    // Play game
    while (head != NULL) {
        // Print board
        printBoard(pairs, SIZE);

        // Get user input
        int x, y;
        printf("Enter two numbers (0-based): ");
        scanf("%d %d", &x, &y);

        // Check pair
        Pair pair = {pairs[x * SIZE + y].first, pairs[x * SIZE + y].second};
        if (checkPair(pair, head)) {
            printf("Match!\n");

            // Remove pair from board
            Node *current = head;
            Node *previous = NULL;
            while (current != NULL && current->pair.first != pair.first && current->pair.second != pair.second) {
                previous = current;
                current = current->next;
            }

            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
        } else {
            printf("No match!\n");
        }
    }

    // Game over
    printf("Congratulations! You won!\n");

    return 0;
}