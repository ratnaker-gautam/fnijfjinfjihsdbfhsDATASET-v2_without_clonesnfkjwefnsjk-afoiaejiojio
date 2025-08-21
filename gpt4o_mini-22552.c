//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200
#define MAX_SENTENCES 100

typedef struct {
    char text[MAX_TEXT_LENGTH];
    int sentence_count;
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH / 10]; // Rough estimate
} Document;

void initialize_document(Document *doc) {
    memset(doc->text, 0, sizeof(doc->text));
    doc->sentence_count = 0;
}

void read_document(Document *doc) {
    printf("Enter your text (type 'END' to finish):\n");
    char line[MAX_TEXT_LENGTH];
    
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "END\n") == 0) {
            break;
        }
        strcat(doc->text, line);
    }
}

void split_into_sentences(Document *doc) {
    char *sentence = strtok(doc->text, ".!?");
    while (sentence != NULL) {
        strcpy(doc->sentences[doc->sentence_count++], sentence);
        sentence = strtok(NULL, ".!?");
    }
}

int is_significant_word(const char *word) {
    const char *stopwords[] = {
        "i", "me", "my", "myself", "we", "our", "ours", 
        "ourselves", "you", "your", "yours", "yourself", 
        "yourselves", "he", "him", "his", "himself", "she", 
        "her", "hers", "herself", "it", "its", "itself", 
        "they", "them", "their", "theirs", "themselves"
    };
    size_t num_stopwords = sizeof(stopwords) / sizeof(stopwords[0]);
    for (size_t i = 0; i < num_stopwords; i++) {
        if (strcasecmp(word, stopwords[i]) == 0) {
            return 0; // Not significant
        }
    }
    return 1; // Significant
}

int score_sentence(const char *sentence) {
    int score = 0;
    char sentence_copy[MAX_TEXT_LENGTH];
    strcpy(sentence_copy, sentence);
    
    char *word = strtok(sentence_copy, " ,.-");
    while (word != NULL) {
        if (is_significant_word(word)) {
            score++;
        }
        word = strtok(NULL, " ,.-");
    }
    
    return score;
}

void summarize_text(Document *doc) {
    int scores[MAX_SENTENCES] = {0};
    int max_score = 0;

    for (int i = 0; i < doc->sentence_count; i++) {
        scores[i] = score_sentence(doc->sentences[i]);
        if (scores[i] > max_score) {
            max_score = scores[i];
        }
    }

    printf("\n=== Summary ===\n");

    for (int i = 0; i < doc->sentence_count; i++) {
        if (scores[i] >= max_score / 2) {
            printf("%s.\n", doc->sentences[i]);
        }
    }
}

int main() {
    Document doc;
    initialize_document(&doc);
    
    read_document(&doc);
    split_into_sentences(&doc);
    summarize_text(&doc);
    
    return 0;
}