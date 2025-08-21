//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 100
#define MAX_HISTORY_SIZE 100

typedef struct {
    char input[MAX_INPUT_SIZE];
    int result;
} History;

char input[MAX_INPUT_SIZE];
int result;
int input_index;
int history_index;
History history[MAX_HISTORY_SIZE];

void clear() {
    input_index = 0;
    result = 0;
    history_index = 0;
    memset(history, 0, sizeof(history));
}

void add_to_input(char c) {
    if (input_index == MAX_INPUT_SIZE) {
        printf("Error: Input too long\n");
        return;
    }
    input[input_index++] = c;
    input[input_index] = '\0';
}

void calculate() {
    int i;
    char *endptr;
    result = strtol(input, &endptr, 10);
    if (endptr!= input + strlen(input)) {
        printf("Error: Invalid input\n");
        return;
    }
    for (i = 0; i < history_index; i++) {
        if (history[i].result == result) {
            printf("Previous result: %d\n", result);
            return;
        }
    }
    history[history_index].result = result;
    history[history_index].input[0] = '\0';
    strcat(history[history_index].input, input);
    history_index++;
    if (history_index == MAX_HISTORY_SIZE) {
        history_index = 0;
    }
}

void print_history() {
    int i;
    for (i = 0; i < history_index; i++) {
        printf("History %d: %s = %d\n", i + 1, history[i].input, history[i].result);
    }
}

int main() {
    clear();
    printf("Welcome to the Scientific Calculator!\n");
    while (1) {
        printf("Input: ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        add_to_input('\0');
        if (strcmp(input, "clear") == 0) {
            clear();
        } else if (strcmp(input, "history") == 0) {
            print_history();
        } else {
            calculate();
        }
    }
    return 0;
}