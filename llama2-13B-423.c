//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_QUESTION_LENGTH 100

// Structure to store information about a knight
typedef struct {
    char name[MAX_NAME_LENGTH];
    char question[MAX_QUESTION_LENGTH];
} knight_t;

// Function to print a message in a medieval style
void print_message(const char* message) {
    printf("Hear ye, hear ye! %s\n", message);
}

// Function to initialize a knight's name and question
void init_knight(knight_t* knight, const char* name, const char* question) {
    strcpy(knight->name, name);
    strcpy(knight->question, question);
}

// Function to print a knight's name and question
void print_knight(knight_t* knight) {
    printf("The brave knight, %s, asks: %s\n", knight->name, knight->question);
}

// Function to determine if a knight's question is correct
int is_correct(knight_t* knight, const char* answer) {
    if (strcmp(knight->question, answer) == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to display the correct answer and the winner
void display_answer(const char* answer, knight_t* winner) {
    printf("The correct answer is: %s\n", answer);
    print_message("The brave knight, ");
    print_knight(winner);
    print_message("has won the tournament!\n");
}

int main() {
    knight_t knight1;
    knight_t knight2;
    knight_t knight3;

    // Initialize the knights' names and questions
    init_knight(&knight1, "Sir Reginald", "What is the capital of Camelot?");
    init_knight(&knight2, "Sir Gareth", "Who is the king of Camelot?");
    init_knight(&knight3, "Sir Percival", "What is the name of the holy grail?");

    // Print the knights' names and questions
    print_knight(&knight1);
    print_knight(&knight2);
    print_knight(&knight3);

    // Wait for the user to enter an answer
    char answer[MAX_QUESTION_LENGTH];
    printf("Enter your answer: ");
    fgets(answer, MAX_QUESTION_LENGTH, stdin);

    // Determine which knight's question is correct
    int correct = is_correct(&knight1, answer);

    // Display the correct answer and the winner
    if (correct) {
        display_answer(answer, &knight1);
    } else {
        printf("Incorrect answer. The correct answer is: %s\n", knight1.question);
    }

    return 0;
}