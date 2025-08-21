//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *text;
    int length;
} Text;

Text text_arr[] = {
    { "The quick brown fox jumps over the lazy dog", 43 },
    { "Lorem ipsum dolor sit amet, consectetur adipiscing elit", 56 },
    { "There is nothing impossible to him who will try", 45 }
};

int num_texts = sizeof(text_arr) / sizeof(Text);

void print_text(Text *text) {
    for (int i = 0; i < text->length; i++) {
        printf("%c", text->text[i]);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Select a random text to display
    int text_idx = rand() % num_texts;
    Text *text = &text_arr[text_idx];

    // Print the text and prompt the user to start typing
    printf("Type the following text as fast as you can:\n");
    print_text(text);

    // Start the timer
    clock_t start_time = clock();

    // Get the input from the user
    char input[text->length + 1];
    scanf("%s", input);

    // Stop the timer
    clock_t end_time = clock();

    // Calculate the typing speed in words per minute (WPM)
    float time_taken = (float)(end_time - start_time) / CLOCKS_PER_SEC;
    float wpm = text->length / 5.0 * 60.0 / time_taken;

    // Print the typing speed
    printf("Your typing speed is %.2f WPM\n", wpm);

    return 0;
}