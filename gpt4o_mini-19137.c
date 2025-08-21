//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LENGTH 512
#define WORDS_IN_TEXT 20

// Sample text for typing speed test
const char *sample_text[] = {
    "The sun is shining bright today.",
    "A gentle breeze whispers through the trees.",
    "The sound of laughter fills the air.",
    "Nature's beauty is all around us.",
    "Peace is found in the quiet moments.",
    "Books take us on journeys without leaving home.",
    "Every leaf tells a story of its own.",
    "Time spent with loved ones is precious.",
    "A cup of tea warms the heart and soul.",
    "Enjoy the little things in life.",
    "The mountains stand tall and proud.",
    "Silence speaks louder than words sometimes.",
    "Creating art brings joy and fulfillment.",
    "The ocean waves dance gracefully ashore.",
    "Music has the power to heal and inspire.",
    "Stars twinkle in the night sky inviting dreams.",
    "Kindness is a language everyone understands.",
    "Every day is a new canvas to paint.",
    "Finding joy in the journey is essential.",
    "Life is a precious gift to cherish.",
    "Gratitude can transform our perspective."
};

// Function to get current time in seconds
double get_time_in_seconds() {
    struct timeval time;
    gettimeofday(&time, NULL);
    return time.tv_sec + time.tv_usec / 1000000.0;
}

// Function to display instructions
void display_instructions() {
    printf("Welcome to the Peaceful Typing Speed Test!\n");
    printf("You will be prompted to type a text that appears.\n");
    printf("When you're ready, press Enter to begin!\n");
    getchar(); // Wait for the user to press Enter
}

// Function to randomly select a sample text
const char* get_random_text() {
    int random_index = rand() % WORDS_IN_TEXT;
    return sample_text[random_index];
}

// Main function to conduct the typing speed test
int main() {
    char user_input[MAX_LENGTH];
    const char *text_to_type;
    double start_time, end_time;
    double time_taken;
    int text_length;
    
    // Seed the random number generator
    srand(time(NULL));
    
    // Display instructions
    display_instructions();
    
    // Select a random text to type
    text_to_type = get_random_text();
    printf("\nType the following text:\n\n");
    printf("\"%s\"\n\n", text_to_type);
    text_length = strlen(text_to_type);
    
    // Start the timer
    start_time = get_time_in_seconds();
    
    // Get the user's input
    fgets(user_input, MAX_LENGTH, stdin);
    
    // End the timer
    end_time = get_time_in_seconds();
    
    // Calculate the time taken for typing
    time_taken = end_time - start_time;

    // Compare user input with the text to type
    if (strncmp(user_input, text_to_type, text_length) == 0) {
        printf("\nWell done! You typed the text correctly.\n");
        
        // Calculate words per minute (WPM)
        int words_typed = 1;
        for (int i = 0; user_input[i] != '\0'; i++) {
            if (user_input[i] == ' ') {
                words_typed++;
            }
        }
        
        double wpm = (words_typed / time_taken) * 60;
        printf("Your typing speed: %.2f WPM\n", wpm);
    } else {
        printf("\nOops! Your typing did not match the text.\n");
        printf("Here was the correct text:\n\"%s\"\n", text_to_type);
    }
    
    // Final thoughts
    printf("\nThank you for participating in the typing speed test.\n");
    printf("May your typing journey be filled with peace and tranquility.\n");

    return 0;
}