//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20
#define BUFFER_SIZE 256

// A structure to hold the game state
typedef struct {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int total_words;
    int correct_typed;
    time_t start_time;
    time_t end_time;
} TypingTest;

// Function prototypes
void initialize_typing_test(TypingTest *test);
void generate_random_words(TypingTest *test);
void display_words(TypingTest *test);
void start_test(TypingTest *test);
void get_input(TypingTest *test);
void calculate_score(TypingTest *test);
void display_result(TypingTest *test);

int main() {
    TypingTest test;
    initialize_typing_test(&test);
    generate_random_words(&test);
    display_words(&test);
    start_test(&test);
    get_input(&test);
    calculate_score(&test);
    display_result(&test);

    return 0;
}

// Initialize the typing test structure
void initialize_typing_test(TypingTest *test) {
    test->total_words = 0;
    test->correct_typed = 0;
    test->start_time = 0;
    test->end_time = 0;
}

// Generate random words for the typing test
void generate_random_words(TypingTest *test) {
    const char *word_list[] = {
        "survive", "scavenge", "hope", "desolation", 
        "rubble", "radioactivity", "danger", "solitude", 
        "mutant", "grit", "endure", "resilience", 
        "oblivion", "darkness", "lost", "crumble", 
        "wasteland", "battle", "survivor", "shelter", 
        "fire", "scarcity", "desperation", "truth", 
        "ambition", "rebuild", "fortitude", "scar", 
        "forgotten", "journey", "echo", "whisper", 
        "silence", "fear", "courage", "dream", 
        "broken", "strength", "fall", "rise", 
        "brokenness", "wander", "explore", "new", 
        "world", "future", "hopeful", "fable", 
        "struggle", "life", "survivors", "existence"
    };

    int word_count = sizeof(word_list) / sizeof(word_list[0]);
    test->total_words = rand() % (MAX_WORDS - 10) + 10; // Generate between 10 and MAX_WORDS

    for (int i = 0; i < test->total_words; i++) {
        strcpy(test->words[i], word_list[rand() % word_count]);
    }
}

// Display the words to be typed
void display_words(TypingTest *test) {
    printf("Words to type:\n");
    for (int i = 0; i < test->total_words; i++) {
        printf("%s ", test->words[i]);
    }
    printf("\n");
}

// Start the typing test
void start_test(TypingTest *test) {
    printf("\nPrepare yourself, survivor... You have 30 seconds...\n");
    printf("Press ENTER to start...\n");
    getchar(); // Wait for user to press ENTER
    test->start_time = time(NULL);
}

// Get user input and calculate the number of correctly typed words
void get_input(TypingTest *test) {
    char input[BUFFER_SIZE];
    time_t current_time;
    
    while (difftime(time(NULL), test->start_time) < 30) {
        printf("\nType: ");
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, test->words[test->correct_typed]) == 0) {
            test->correct_typed++;
            printf("Correct! Next one...\n");
        } else {
            printf("Incorrect! Keep trying...\n");
        }
    }

    test->end_time = time(NULL);
}

// Calculate and display the results of the typing test
void calculate_score(TypingTest *test) {
    double time_taken = difftime(test->end_time, test->start_time);
    double speed = (test->correct_typed / time_taken) * 60; // words per minute

    printf("\nTime's up!\n");
    printf("Total words typed correctly: %d/%d\n", test->correct_typed, test->total_words);
    printf("Your typing speed: %.2f words per minute\n", speed);
}

// Display the final results
void display_result(TypingTest *test) {
    printf("\nThe wasteland has tested your skills...\n");
    printf("You are left with the echoes of your words...\n");
    printf("Remember: every keystroke matters in this desolate world.\n");
}