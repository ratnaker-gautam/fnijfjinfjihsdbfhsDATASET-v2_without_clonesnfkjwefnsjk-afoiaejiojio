//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: realistic
#include <stdio.h>
#include <string.h>

// Function to calculate TF-IDF for a word in a document
float calculateTFIDF(char* word, char* document) {
    int wordLength = strlen(word);
    int documentLength = strlen(document);

    int wordCount = 0;
    int documentCount = 0;

    // Count the number of times the word appears in the document
    for (int i = 0; i < wordLength; i++) {
        if (word[i] == document[i]) {
            wordCount++;
        }
    }

    // Count the number of times the word appears in the entire document collection
    for (int i = 0; i < documentLength; i++) {
        if (document[i] == word[i]) {
            documentCount++;
        }
    }

    // Calculate the TF-IDF
    float tf = (float)wordCount / documentLength;
    float idf = log((float)documentCount / (float)(wordLength + 1));
    float tfidf = tf * idf;

    return tfidf;
}

int main() {
    char* document = "This is a sample document. It contains some words like sample, document, and words.";
    char* words[] = {"sample", "document", "words"};

    // Calculate TF-IDF for each word in the document
    float tfidfs[3] = {0};
    for (int i = 0; i < 3; i++) {
        tfidfs[i] = calculateTFIDF(words[i], document);
    }

    // Print the TF-IDF values for each word
    printf("TF-IDF for'sample': %f\n", tfidfs[0]);
    printf("TF-IDF for 'document': %f\n", tfidfs[1]);
    printf("TF-IDF for 'words': %f\n", tfidfs[2]);

    return 0;
}