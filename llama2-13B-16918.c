//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE 100
#define MAX_NAME 20

// Global variables
char name[MAX_NAME];
char message[MAX_LINE];
int count = 0;

// Functions
void get_name(void);
void generate_message(void);
void print_message(void);

int main(void)
{
    // Welcome message
    printf("Welcome to my romantic message generator!\n");

    // Get the name of the person you love
    get_name();

    // Generate the message
    generate_message();

    // Print the message
    print_message();

    // Exit the program
    return 0;
}

// Functions
void get_name(void)
{
    printf("What is the name of the person you love? ");
    fgets(name, MAX_NAME, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove the newline character
}

void generate_message(void)
{
    // Create a random number of lines
    int lines = rand() % 5 + 2;

    // Generate the message lines
    for (int i = 0; i < lines; i++) {
        // Generate a random word or phrase
        char word[20];
        int word_len = rand() % 10 + 1;
        for (int j = 0; j < word_len; j++) {
            word[j] = 'a' + (rand() % 26);
        }
        word[word_len] = '\0';

        // Create the message line
        message[count++] = word;
        message[count++] = ' ';
    }
    message[count] = '\0';
}

void print_message(void)
{
    printf("My dear %s, \n", name);
    printf("%s\n", message);
}