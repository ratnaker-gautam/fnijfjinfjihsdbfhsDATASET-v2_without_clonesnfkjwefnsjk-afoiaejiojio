//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in a sentence
#define MAX_WORDS_IN_SENTENCE 100

// Define the maximum number of sentences in a paragraph
#define MAX_SENTENCES_IN_PARAGRAPH 100

// Define the maximum number of paragraphs in a text
#define MAX_PARAGRAPHS_IN_TEXT 100

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the structure of a sentence
typedef struct {
    Word words[MAX_WORDS_IN_SENTENCE];
    int num_words;
} Sentence;

// Define the structure of a paragraph
typedef struct {
    Sentence sentences[MAX_SENTENCES_IN_PARAGRAPH];
    int num_sentences;
} Paragraph;

// Define the structure of a text
typedef struct {
    Paragraph paragraphs[MAX_PARAGRAPHS_IN_TEXT];
    int num_paragraphs;
} Text;

// Read a text from a file
Text read_text(char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Allocate memory for the text
    Text text;

    // Read the text from the file
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Split the line into paragraphs
        char *paragraph_start = line;
        while (*paragraph_start != '\0') {
            // Find the end of the paragraph
            char *paragraph_end = strchr(paragraph_start, '\n');
            if (paragraph_end == NULL) {
                paragraph_end = strchr(paragraph_start, '\0');
            }

            // Allocate memory for the paragraph
            Paragraph paragraph;

            // Split the paragraph into sentences
            char *sentence_start = paragraph_start;
            while (*sentence_start != '\0') {
                // Find the end of the sentence
                char *sentence_end = strchr(sentence_start, '.');
                if (sentence_end == NULL) {
                    sentence_end = strchr(sentence_start, '\n');
                    if (sentence_end == NULL) {
                        sentence_end = strchr(sentence_start, '\0');
                    }
                }

                // Allocate memory for the sentence
                Sentence sentence;

                // Split the sentence into words
                char *word_start = sentence_start;
                while (*word_start != '\0') {
                    // Find the end of the word
                    char *word_end = strchr(word_start, ' ');
                    if (word_end == NULL) {
                        word_end = strchr(word_start, '.');
                        if (word_end == NULL) {
                            word_end = strchr(word_start, '\n');
                            if (word_end == NULL) {
                                word_end = strchr(word_start, '\0');
                            }
                        }
                    }

                    // Allocate memory for the word
                    Word word;

                    // Copy the word into the struct
                    strncpy(word.word, word_start, word_end - word_start);
                    word.word[word_end - word_start] = '\0';

                    // Increment the count of the word
                    word.count++;

                    // Add the word to the sentence
                    sentence.words[sentence.num_words] = word;
                    sentence.num_words++;

                    // Move the pointer to the next word
                    word_start = word_end + 1;
                }

                // Add the sentence to the paragraph
                paragraph.sentences[paragraph.num_sentences] = sentence;
                paragraph.num_sentences++;

                // Move the pointer to the next sentence
                sentence_start = sentence_end + 1;
            }

            // Add the paragraph to the text
            text.paragraphs[text.num_paragraphs] = paragraph;
            text.num_paragraphs++;

            // Move the pointer to the next paragraph
            paragraph_start = paragraph_end + 1;
        }
    }

    // Close the file
    fclose(file);

    // Return the text
    return text;
}

// Print the word count for a text
void print_word_count(Text text) {
    // Loop through the paragraphs in the text
    for (int i = 0; i < text.num_paragraphs; i++) {
        // Loop through the sentences in the paragraph
        for (int j = 0; j < text.paragraphs[i].num_sentences; j++) {
            // Loop through the words in the sentence
            for (int k = 0; k < text.paragraphs[i].sentences[j].num_words; k++) {
                // Print the word and its count
                printf("%s: %d\n", text.paragraphs[i].sentences[j].words[k].word, text.paragraphs[i].sentences[j].words[k].count);
            }
        }
    }
}

// Free the memory allocated for a text
void free_text(Text text) {
    // Loop through the paragraphs in the text
    for (int i = 0; i < text.num_paragraphs; i++) {
        // Loop through the sentences in the paragraph
        for (int j = 0; j < text.paragraphs[i].num_sentences; j++) {
            // Free the memory allocated for the sentence
            free(text.paragraphs[i].sentences[j].words);
        }

        // Free the memory allocated for the paragraph
        free(text.paragraphs[i].sentences);
    }

    // Free the memory allocated for the text
    free(text.paragraphs);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Read the text from the file
    Text text = read_text(argv[1]);

    // Print the word count for the text
    print_word_count(text);

    // Free the memory allocated for the text
    free_text(text);

    return EXIT_SUCCESS;
}