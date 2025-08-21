//Falcon-180B DATASET v1.0 Category: Data mining ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of words in a sentence
#define MAX_WORDS 1000

// Define the structure for a word
typedef struct {
    char word[50];
    int frequency;
} Word;

// Function to compare two words
int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    
    return strcmp(word1->word, word2->word);
}

// Function to read a sentence from the user
void read_sentence(char sentence[]) {
    printf("Enter a sentence: ");
    fgets(sentence, 1000, stdin);
    
    // Remove the newline character from the end of the sentence
    sentence[strcspn(sentence, "\n")] = '\0';
}

// Function to tokenize a sentence into words
int tokenize_sentence(char sentence[], Word words[], int max_words) {
    int num_words = 0;
    char *token;
    
    // Split the sentence into words using space as the delimiter
    token = strtok(sentence, " ");
    while (token!= NULL && num_words < max_words) {
        strcpy(words[num_words].word, token);
        words[num_words].frequency = 1;
        num_words++;
        token = strtok(NULL, " ");
    }
    
    return num_words;
}

// Function to sort the words by frequency in descending order
void sort_words(Word words[], int num_words) {
    qsort(words, num_words, sizeof(Word), compare_words);
}

// Function to print the top n frequent words
void print_top_words(Word words[], int num_words, int n) {
    printf("Top %d frequent words:\n", n);
    for (int i = 0; i < n && i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char sentence[1000];
    Word words[MAX_WORDS];
    int num_words;
    
    // Read a sentence from the user
    read_sentence(sentence);
    
    // Tokenize the sentence into words
    num_words = tokenize_sentence(sentence, words, MAX_WORDS);
    
    // Sort the words by frequency in descending order
    sort_words(words, num_words);
    
    // Print the top 10 frequent words
    print_top_words(words, num_words, 10);
    
    return 0;
}