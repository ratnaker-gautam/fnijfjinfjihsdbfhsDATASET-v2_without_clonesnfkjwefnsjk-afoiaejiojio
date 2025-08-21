//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_OPERATIONS 10

typedef struct {
    char name[32];
    int score;
} Player;

typedef struct {
    char operation;
    double operand1;
    double operand2;
} Operation;

Player players[MAX_PLAYERS];
Operation operations[MAX_OPERATIONS];
int num_players;
int num_operations;

void init_game() {
    num_players = 0;
    num_operations = 0;
}

void add_player(char *name) {
    if (num_players < MAX_PLAYERS) {
        strcpy(players[num_players].name, name);
        players[num_players].score = 0;
        num_players++;
    }
}

void add_operation(char operation, double operand1, double operand2) {
    if (num_operations < MAX_OPERATIONS) {
        operations[num_operations].operation = operation;
        operations[num_operations].operand1 = operand1;
        operations[num_operations].operand2 = operand2;
        num_operations++;
    }
}

double calculate_result(Operation operation) {
    switch (operation.operation) {
        case '+':
            return operation.operand1 + operation.operand2;
        case '-':
            return operation.operand1 - operation.operand2;
        case '*':
            return operation.operand1 * operation.operand2;
        case '/':
            return operation.operand1 / operation.operand2;
        case '^':
            return pow(operation.operand1, operation.operand2);
        default:
            return NAN;
    }
}

void process_operations() {
    for (int i = 0; i < num_operations; i++) {
        double result = calculate_result(operations[i]);
        for (int j = 0; j < num_players; j++) {
            if (players[j].score == result) {
                players[j].score++;
            }
        }
    }
}

void print_results() {
    for (int i = 0; i < num_players; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    init_game();

    // Add players
    add_player("Player 1");
    add_player("Player 2");
    add_player("Player 3");
    add_player("Player 4");

    // Add operations
    add_operation('+', 1, 2);
    add_operation('-', 3, 4);
    add_operation('*', 5, 6);
    add_operation('/', 7, 8);
    add_operation('^', 9, 10);

    // Process operations
    process_operations();

    // Print results
    print_results();

    return 0;
}