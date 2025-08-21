//GEMINI-pro DATASET v1.0 Category: Educational ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of characters in a string
#define MAX_STR_LEN 100

// Define the maximum number of words in a sentence
#define MAX_WORDS 10

// Define the maximum number of characters in a word
#define MAX_WORD_LEN 20

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

// Define the structure of a sentence
typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Sentence;

// Define the structure of a document
typedef struct {
    Sentence sentences[MAX_STR_LEN];
    int num_sentences;
} Document;

// Function to create a new document
Document* create_document() {
    Document* doc = malloc(sizeof(Document));
    doc->num_sentences = 0;
    return doc;
}

// Function to add a new sentence to a document
void add_sentence(Document* doc, Sentence sentence) {
    doc->sentences[doc->num_sentences] = sentence;
    doc->num_sentences++;
}

// Function to create a new sentence
Sentence create_sentence() {
    Sentence sentence;
    sentence.num_words = 0;
    return sentence;
}

// Function to add a new word to a sentence
void add_word(Sentence* sentence, Word word) {
    sentence->words[sentence->num_words] = word;
    sentence->num_words++;
}

// Function to create a new word
Word create_word(char* word) {
    Word new_word;
    strcpy(new_word.word, word);
    new_word.count = 1;
    return new_word;
}

// Function to find a word in a sentence
int find_word(Sentence* sentence, char* word) {
    for (int i = 0; i < sentence->num_words; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to count the number of occurrences of a word in a document
int count_word_occurrences(Document* doc, char* word) {
    int count = 0;
    for (int i = 0; i < doc->num_sentences; i++) {
        int index = find_word(&doc->sentences[i], word);
        if (index != -1) {
            count += doc->sentences[i].words[index].count;
        }
    }
    return count;
}

// Function to print a document
void print_document(Document* doc) {
    for (int i = 0; i < doc->num_sentences; i++) {
        for (int j = 0; j < doc->sentences[i].num_words; j++) {
            printf("%s ", doc->sentences[i].words[j].word);
        }
        printf("\n");
    }
}

// Function to free the memory allocated for a document
void free_document(Document* doc) {
    for (int i = 0; i < doc->num_sentences; i++) {
        free(doc->sentences[i].words);
    }
    free(doc);
}

// Main function
int main() {
    // Create a new document
    Document* doc = create_document();

    // Add some sentences to the document
    Sentence sentence1 = create_sentence();
    add_word(&sentence1, create_word("The"));
    add_word(&sentence1, create_word("quick"));
    add_word(&sentence1, create_word("brown"));
    add_word(&sentence1, create_word("fox"));
    add_word(&sentence1, create_word("jumps"));
    add_word(&sentence1, create_word("over"));
    add_word(&sentence1, create_word("the"));
    add_word(&sentence1, create_word("lazy"));
    add_word(&sentence1, create_word("dog"));
    add_sentence(doc, sentence1);

    Sentence sentence2 = create_sentence();
    add_word(&sentence2, create_word("The"));
    add_word(&sentence2, create_word("quick"));
    add_word(&sentence2, create_word("brown"));
    add_word(&sentence2, create_word("fox"));
    add_word(&sentence2, create_word("jumps"));
    add_word(&sentence2, create_word("over"));
    add_word(&sentence2, create_word("the"));
    add_word(&sentence2, create_word("lazy"));
    add_word(&sentence2, create_word("dog"));
    add_sentence(doc, sentence2);

    // Print the document
    print_document(doc);

    // Count the number of occurrences of a word in the document
    int count = count_word_occurrences(doc, "the");
    printf("The word 'the' occurs %d times in the document.\n", count);

    // Free the memory allocated for the document
    free_document(doc);

    return 0;
}