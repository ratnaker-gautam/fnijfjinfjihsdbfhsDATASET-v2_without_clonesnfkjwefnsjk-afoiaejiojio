//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: relaxed
// C Text Summarizer using TF-IDF Vectorization

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Tokenization and stop word removal
char **tokenize(char *text) {
    char **tokens = malloc(1000 * sizeof(char *));
    int tokenCount = 0;
    char *token = strtok(text, " ,.-");
    while (token != NULL) {
        if (strcmp(token, "a") != 0 && strcmp(token, "the") != 0 && strcmp(token, "of") != 0) {
            tokens[tokenCount++] = token;
        }
        token = strtok(NULL, " ,.-");
    }
    return tokens;
}

// Term frequency calculation
int *termFrequency(char **tokens, int count) {
    int *tf = calloc(1000, sizeof(int));
    for (int i = 0; i < count; i++) {
        tf[i] = 1;
    }
    return tf;
}

// Inverse document frequency calculation
double *inverseDocumentFrequency(char **docs, int docCount, char **tokens, int count) {
    double *idf = calloc(1000, sizeof(double));
    for (int i = 0; i < count; i++) {
        int df = 0;
        for (int j = 0; j < docCount; j++) {
            if (strstr(docs[j], tokens[i]) != NULL) {
                df++;
            }
        }
        idf[i] = log10((double)docCount / df);
    }
    return idf;
}

// TF-IDF calculation
double *tfIdf(int *tf, double *idf, int count) {
    double *tfidf = calloc(1000, sizeof(double));
    for (int i = 0; i < count; i++) {
        tfidf[i] = tf[i] * idf[i];
    }
    return tfidf;
}

// Sentence scoring
double *sentenceScoring(char **sentences, int count, double *tfidf, int tokenCount) {
    double *scores = calloc(count, sizeof(double));
    for (int i = 0; i < count; i++) {
        char **words = tokenize(sentences[i]);
        int *s_tf = termFrequency(words, tokenCount);
        for (int j = 0; j < tokenCount; j++) {
            scores[i] += s_tf[j] * tfidf[j];
        }
        free(words);
        free(s_tf);
    }
    return scores;
}

// Sentence extraction
char **extractSummary(char **sentences, double *scores, int count, int summarySize) {
    char **summary = malloc(summarySize * sizeof(char *));
    for (int i = 0; i < summarySize; i++) {
        int maxIndex = 0;
        double maxScore = -1;
        for (int j = 0; j < count; j++) {
            if (scores[j] > maxScore) {
                maxScore = scores[j];
                maxIndex = j;
            }
        }
        summary[i] = sentences[maxIndex];
        scores[maxIndex] = -1; // Mark as already selected
    }
    return summary;
}

// Main function
int main() {
    // Input documents
    char *docs[] = {"Text Document 1", "Text Document 2", "Text Document 3", "Text Document 4", "Text Document 5"};
    int docCount = 5;

    // Tokenization
    char **tokens = tokenize("The quick brown fox jumps over the lazy dog");
    int tokenCount = 0;
    while (tokens[tokenCount] != NULL) {
        tokenCount++;
    }

    // Term frequency calculation
    int *tf = termFrequency(tokens, tokenCount);

    // Inverse document frequency calculation
    double *idf = inverseDocumentFrequency(docs, docCount, tokens, tokenCount);

    // TF-IDF calculation
    double *tfidf = tfIdf(tf, idf, tokenCount);

    // Splitting documents into sentences
    char **sentences[] = {{"Sentence 1", "Sentence 2", "Sentence 3"}, {"Sentence 1", "Sentence 2", "Sentence 3"}, {"Sentence 1", "Sentence 2", "Sentence 3"}};
    int sentenceCounts[] = {3, 3, 3};

    // Sentence scoring
    int totalSentences = 0;
    for (int i = 0; i < docCount; i++) {
        totalSentences += sentenceCounts[i];
    }
    double *scores = sentenceScoring((char **)sentences[0], sentenceCounts[0], tfidf, tokenCount);

    // Sentence extraction
    int summarySize = 2;
    char **summary = extractSummary((char **)sentences[0], scores, sentenceCounts[0], summarySize);

    // Print the summary
    printf("Summary:\n");
    for (int i = 0; i < summarySize; i++) {
        printf("%s\n", summary[i]);
    }

    // Cleanup
    free(tokens);
    free(tf);
    free(idf);
    free(tfidf);
    free(scores);
    free(summary);

    return 0;
}