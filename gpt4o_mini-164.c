//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Max lengths for the input
#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define SENTENCE_DELIMITER ".!?"

// Function to get the next sentence from the text
char* get_next_sentence(char** text) {
    static char sentence[MAX_SUMMARY_LENGTH];
    int index = 0;

    while (**text && !strchr(SENTENCE_DELIMITER, **text)) {
        if (index < MAX_SUMMARY_LENGTH - 1) {
            sentence[index++] = **text;
        }
        (*text)++;
    }

    if (index > 0) { // To avoid returning an empty sentence
        sentence[index++] = '\0';
        if (**text) (*text)++; // Move past the delimiter
        return sentence;
    } else {
        return NULL;
    }
}

// Function to summarize text by extracting key sentences
void summarize_text(const char* text) {
    char* mutable_text = strdup(text); // Create a mutable copy of text
    char* ptr = mutable_text;
    char* sentence;

    printf("Here's a surprising summary:\n");

    // Extract sentences
    int sentence_count = 0;
    while ((sentence = get_next_sentence(&ptr)) != NULL && sentence_count < 5) {
        // This very basic algorithm just selects the first few sentences
        // for brevity. You can add more complex logic here.
        printf("%s\n", sentence);
        sentence_count++;
    }

    free(mutable_text);
}

// Main function
int main() {
    const char text[] = "Surprise! Did you know that coding can be both fun and easy? "
                        "Many people are intimidated by programming. "
                        "In reality, learning to code is like learning a new language. "
                        "It's challenging, but the rewards are tremendous. "
                        "You can build apps, websites, and even games! "
                        "The possibilities are endless if you give it a try. "
                        "Are you ready for the amazing journey that is coding? "
                        "Don't miss out on this fantastic opportunity!";
    
    summarize_text(text);

    return 0;
}