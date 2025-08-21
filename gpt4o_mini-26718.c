//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void analyze_page_content(const char *content);
int count_words(const char *text);
void display_word_count(int word_count);

// Simulated web page content (for demonstration purposes)
const char *page_content = 
    "Welcome to our whimsical browser plugin!\n"
    "This plugin will count the words right on your page.\n"
    "Feel free to have some fun while you explore many words here.\n"
    "Count them all, and let the numbers flow!\n"
    "Here's a little joke to lighten your day:\n"
    "Why don't scientists trust atoms? Because they make up everything!\n";

int main() {
    printf("Starting the Word Count Browser Plugin...\n");
    analyze_page_content(page_content);
    return 0;
}

// Analyze the content of the page
void analyze_page_content(const char *content) {
    printf("Analyzing page content...\n");
    int word_count = count_words(content);
    display_word_count(word_count);
}

// Count the number of words in the provided text
int count_words(const char *text) {
    int count = 0;
    int in_word = 0;

    for (const char *p = text; *p != '\0'; p++) {
        if (isspace(*p)) {
            in_word = 0; // we're outside a word
        } else if (!in_word) {
            in_word = 1; // we found the start of a word
            count++; // increment our word count
        }
    }

    return count;
}

// Display the total word count with a bit of humor
void display_word_count(int word_count) {
    printf("Overall, we found a total of %d words!\n", word_count);
    printf("That's more words than you can shake a stick at!\n");
    if (word_count < 50) {
        printf("Looks like this page is on the minimalist side! 🌱\n");
    } else if (word_count < 200) {
        printf("This page has a decent amount of text to chew on! 😊\n");
    } else {
        printf("Wow! That's quite a hefty tome! 📚 Grab some snacks!\n");
    }
    printf("Thanks for using our whimsical browser plugin! 🎉\n");
}