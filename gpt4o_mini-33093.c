//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 10
#define TIME_LIMIT 30

void generate_random_text(char random_text[][MAX_WORD_LENGTH], int num_words) {
    const char *word_bank[] = {
        "amazing", "incredible", "fantastic", "shocking", "astounding", 
        "surprising", "mind-blowing", "jaw-dropping", "unbelievable", 
        "extraordinary", "remarkable", "stunning", "bizarre", "quirky", 
        "unforeseen", "marvelous", "fantabulous", "spectacular", "spectacle", 
        "bewildering", "unusual", "strange", "fabulous", "wondrous", 
        "startling", "eye-opening", "alluring", "scintillating", 
        "dazzling", "unpredictable", "flabbergasting", "amusing",
        "enthralling", "thrilling", "freakish", "beautiful", 
        "cute", "compelling", "engaging", "captivating", "hypnotic", 
        "mind-bending", "interesting", "fascinating", "tantalizing", 
        "confounding", "mysterious", "capturing", "remarking", "puzzling"
    };
    int word_bank_size = sizeof(word_bank) / sizeof(word_bank[0]);

    srand(time(NULL));

    for (int i = 0; i < num_words; i++) {
        strcpy(random_text[i], word_bank[rand() % word_bank_size]);
    }
}

int main() {
    char random_text[MAX_WORDS][MAX_WORD_LENGTH];
    char user_input[1000];
    int num_words = 10;  // Number of words to test
    int words_correct = 0;
    
    generate_random_text(random_text, num_words);

    printf("Welcome to the Shocking Typing Speed Test! 😱\n");
    printf("Type the following words as quickly as you can:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s ", random_text[i]);
    }
    printf("\n\n");

    printf("Get ready! You have %d seconds to type the words above! 🕒\n", TIME_LIMIT);
    printf("Press Enter when you are ready to start...\n");
    getchar();

    time_t start_time = time(NULL);
    printf("GO! 🚀 Start typing now:\n");

    fgets(user_input, sizeof(user_input), stdin);
    time_t end_time = time(NULL);

    double time_taken = difftime(end_time, start_time);

    if (time_taken > TIME_LIMIT) {
        printf("Time's up! ⏳ You took %.2f seconds, which is more than the allowed time!\n", time_taken);
    } else {
        printf("You finished in %.2f seconds! Let's see how you did...\n", time_taken);
    }

    char *token = strtok(user_input, " ");
    for (int i = 0; i < num_words && token != NULL; i++) {
        if (strcmp(token, random_text[i]) == 0) {
            words_correct++;
        }
        token = strtok(NULL, " ");
    }

    printf("You typed %d out of %d words correctly! 🎉\n", words_correct, num_words);
    double accuracy = ((double)words_correct / num_words) * 100.0;
    printf("Your accuracy is %.2f%%.\n", accuracy);

    printf("Press any key to exit...\n");
    getchar(); // Wait for user input before exiting
    return 0;
}