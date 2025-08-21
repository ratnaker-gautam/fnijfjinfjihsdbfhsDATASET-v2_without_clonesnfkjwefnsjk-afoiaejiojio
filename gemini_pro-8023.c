//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

// function to read the stop words from a file and store them in an array
char* stop_words[MAX_WORDS];
int num_stop_words = 0;
void read_stop_words(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening stop words file");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, fp)) {
        // remove trailing newline character
        line[strcspn(line, "\n")] = '\0';
        // convert word to lowercase
        for (int i = 0; line[i] != '\0'; i++) {
            line[i] = tolower(line[i]);
        }
        // add word to stop words array
        stop_words[num_stop_words++] = strdup(line);
    }

    fclose(fp);
}

// function to tokenize a string and store the words in an array
char* words[MAX_WORDS];
int num_words = 0;
void tokenize_string(char* str) {
    // remove all non-alphabetic characters and convert to lowercase
    char* p = str;
    while (*p != '\0') {
        if (!isalpha(*p)) {
            *p = ' ';
        } else {
            *p = tolower(*p);
        }
        p++;
    }

    // tokenize the string
    char* token = strtok(str, " ");
    while (token != NULL) {
        // add word to words array
        words[num_words++] = strdup(token);
        token = strtok(NULL, " ");
    }
}

// function to calculate the sentiment of a string
int calculate_sentiment(char* str) {
    // tokenize the string
    tokenize_string(str);

    // calculate the sentiment of each word
    int sentiment = 0;
    for (int i = 0; i < num_words; i++) {
        // check if word is a stop word
        int is_stop_word = 0;
        for (int j = 0; j < num_stop_words; j++) {
            if (strcmp(words[i], stop_words[j]) == 0) {
                is_stop_word = 1;
                break;
            }
        }

        // if word is not a stop word, then check its sentiment
        if (!is_stop_word) {
            // use a sentiment dictionary to look up the sentiment of the word
            int word_sentiment = 0; // TODO: replace with actual sentiment lookup

            // add the word's sentiment to the total sentiment
            sentiment += word_sentiment;
        }
    }

    // return the total sentiment
    return sentiment;
}

// main function
int main() {
    // read the stop words from the file
    read_stop_words("stop_words.txt");

    // get the input string from the user
    char str[1000];
    printf("Enter a string: ");
    gets(str);

    // calculate the sentiment of the string
    int sentiment = calculate_sentiment(str);

    // print the sentiment of the string
    printf("The sentiment of the string is %d\n", sentiment);

    return 0;
}