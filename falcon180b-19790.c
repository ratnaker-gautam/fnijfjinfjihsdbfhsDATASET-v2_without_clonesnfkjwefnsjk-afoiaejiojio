//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 20
#define MAX_SENTENCE_LEN 100
#define MAX_PARAGRAPH_LEN 200
#define MAX_ARTICLE_LEN 1000

// Function to count words in a sentence
int count_words(char *sentence)
{
    int count = 0;
    char *word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count sentences in a paragraph
int count_sentences(char *paragraph)
{
    int count = 0;
    char *sentence = strtok(paragraph, ".?!;:");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".?!;:");
    }
    return count;
}

// Function to count paragraphs in an article
int count_paragraphs(char *article)
{
    int count = 0;
    char *paragraph = strtok(article, "\n");
    while (paragraph!= NULL) {
        count++;
        paragraph = strtok(NULL, "\n");
    }
    return count;
}

// Function to analyze the article
void analyze_article(char *article)
{
    int num_words = 0, num_sentences = 0, num_paragraphs = 0;
    char *sentence = strtok(article, "\n");
    while (sentence!= NULL) {
        num_sentences++;
        num_words += count_words(sentence);
        sentence = strtok(NULL, "\n");
    }
    num_paragraphs = count_paragraphs(article);
    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);
}

int main()
{
    char article[MAX_ARTICLE_LEN];
    printf("Enter the article:\n");
    fgets(article, MAX_ARTICLE_LEN, stdin);
    analyze_article(article);
    return 0;
}