//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 200
#define MAX_WORD_LENGTH 30
#define PROMPT_LENGTH 256

// Function to generate a random word from a predefined list
void generate_sentence(char *sentence, int word_count) {
    const char *words[MAX_WORDS] = {
        "algorithm", "computer", "programming", "function", "syntax", "variable",
        "pointer", "loop", "array", "string", "condition", "compiler", 
        "debugging", "memory", "object", "structure", "class", "inheritance", 
        "recursion", "exception", "thread", "performance", "optimization", 
        "hashing", "database", "networking", "interface", "protocol", 
        "runtime", "development", "application", "module", "framework", 
        "source", "repository", "versioning", "commit", "merge", "branch",
        "system", "architecture", "design", "algorithmic", "data", "input",
        "output", "test", "automation", "script", "batch", "compile", 
        "execute", "analysis", "debug", "error", "warning", "message", 
        "log", "event", "signal", "callback", "call", "invoke", "framework",
        "functionality", "library", "dependency", "thread", "responsive", 
        "user", "interface", "experience", "visual", "design", "style",
        "adaptation", "context", "scenario", "workflow", "process", 
        "iteration", "solution", "functionality", "criterion", "interaction", 
        "assessment", "evaluation", "integration", "deployment", "installation",
        "configuration", "administration", "monitoring", "incident", "management"
    };
    
    sentence[0] = '\0'; // Start with an empty sentence
    for (int i = 0; i < word_count; i++) {
        strcat(sentence, words[rand() % MAX_WORDS]);
        if (i < word_count - 1) strcat(sentence, " ");
    }
}

void welcome_message() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will type a sentence generated from random programming words.\n");
    printf("Try to type it as fast and accurately as possible!\n\n");
    printf("Press Enter to start...\n");
    getchar();
}

int get_typing_speed(double time_taken, int word_count) {
    return (int)((word_count / time_taken) * 60);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sentence[PROMPT_LENGTH];
    int word_count = 10; // You can change this for a longer or shorter test

    welcome_message();
    generate_sentence(sentence, word_count);

    printf("Type the following sentence:\n");
    printf("\"%s\"\n\n", sentence);

    char input[PROMPT_LENGTH];
    clock_t start_time = clock(); // Start timing

    // Read user input
    fgets(input, PROMPT_LENGTH, stdin);
    clock_t end_time = clock(); // End timing

    // Calculate the time taken
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Remove the trailing newline character from input
    input[strcspn(input, "\n")] = 0;

    // Check the accuracy
    if (strcmp(input, sentence) == 0) {
        int speed = get_typing_speed(time_taken, word_count);
        printf("Congratulations! You typed it correctly.\n");
        printf("Your typing speed: %d words per minute.\n", speed);
    } else {
        printf("Oops! There were some errors in your typing.\n");
        printf("Here is what you typed:\n");
        printf("\"%s\"\n", input);
        printf("And here is the correct sentence:\n");
        printf("\"%s\"\n", sentence);
    }

    return 0;
}