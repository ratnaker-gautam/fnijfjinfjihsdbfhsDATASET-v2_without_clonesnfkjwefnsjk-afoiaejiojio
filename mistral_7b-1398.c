//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256
#define NUM_OPTIONS 5

typedef struct {
    char description[100];
    char* next_option;
} Option;

Option options[NUM_OPTIONS] = {
    {"You see a door to the north.", "north"},
    {"You see a table with a vase on it.", "table"},
    {"You see a dark alley to the east.", "east"},
    {"You see a chest with a lock.", "chest"},
    {"You see a staircase leading down.", "staircase_down"}
};

char current_room[100];
char input[MAX_INPUT_SIZE];
Option* current_option = NULL;

void print_room() {
    printf("%s\n", current_room);
    if (current_option != NULL) {
        printf("(%s)\n", current_option->description);
    }
}

void parse_input(char* input) {
    char* token = strtok(input, " ");
    while (token != NULL) {
        for (int i = 0; i < NUM_OPTIONS; i++) {
            if (strcmp(token, options[i].next_option) == 0) {
                current_option = &options[i];
                break;
            }
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    strcpy(current_room, "You are in a small room.");

    while (1) {
        print_room();
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0';
        parse_input(input);

        if (current_option != NULL) {
            strcpy(current_room, current_option->description);
            current_option = NULL;
        }
    }

    return 0;
}