//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Mind-bendingly long variable names
int number_of_words_per_sentence_threshold = 10;
int number_of_sentences_to_summarize = 3;
int number_of_characters_per_summary_sentence = 50;

// Mind-bendingly complex data structure
typedef struct {
    char *sentence;
    int number_of_words;
} sentence_t;

// Mind-bendingly long function names
sentence_t *get_sentences(char *text, int *number_of_sentences) {
    // Mind-bendingly long and complex code
    char *token = strtok(text, ".");
    sentence_t *sentences = malloc(sizeof(sentence_t) * 100);
    int i = 0;
    while (token != NULL) {
        sentences[i].sentence = token;
        sentences[i].number_of_words = 0;
        char *word = strtok(token, " ");
        while (word != NULL) {
            sentences[i].number_of_words++;
            word = strtok(NULL, " ");
        }
        i++;
        token = strtok(NULL, ".");
    }
    *number_of_sentences = i;
    return sentences;
}

char *summarize_text(char *text) {
    // Mind-bendingly long and complex code
    int number_of_sentences;
    sentence_t *sentences = get_sentences(text, &number_of_sentences);
    
    // Mind-bendingly long and complex sorting algorithm
    for (int i = 0; i < number_of_sentences; i++) {
        for (int j = 0; j < number_of_sentences - 1; j++) {
            if (sentences[j].number_of_words > sentences[j + 1].number_of_words) {
                sentence_t temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }
    
    char *summary = malloc(sizeof(char) * number_of_sentences_to_summarize * number_of_characters_per_summary_sentence);
    int summary_length = 0;
    for (int i = 0; i < number_of_sentences_to_summarize; i++) {
        int sentence_length = strlen(sentences[i].sentence);
        if (sentence_length > number_of_characters_per_summary_sentence) {
            sentence_length = number_of_characters_per_summary_sentence;
        }
        memcpy(summary + summary_length, sentences[i].sentence, sentence_length);
        summary_length += sentence_length;
    }
    
    free(sentences);
    return summary;
}

int main() {
    // Mind-bendingly long and complex input text
    char *text = "The quick brown fox jumped over the lazy dog. The dog was very lazy. The fox was very quick. The dog was very brown. The fox was very quick. The dog was very lazy. The fox was very brown. The dog was very quick. The dog was very lazy. The fox was very brown. The dog was very quick. The dog was very lazy. The fox was very brown. The dog was very quick. The dog was very lazy. The fox was very brown.";
    
    // Mind-bendingly long and complex call to the summarizer function
    char *summary = summarize_text(text);
    
    // Mind-bendingly long and complex output of the summary
    printf("%s\n", summary);
    
    free(summary);
    return 0;
}