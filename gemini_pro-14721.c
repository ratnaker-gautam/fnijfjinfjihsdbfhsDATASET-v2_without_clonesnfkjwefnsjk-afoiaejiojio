//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000

typedef struct word_node {
    char* word;
    int count;
    struct word_node* next;
} word_node;

word_node* head = NULL;
int num_words = 0;

void add_word(char* word) {
    word_node* new_node = malloc(sizeof(word_node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = head;
    head = new_node;
    num_words++;
}

void count_words(char* text) {
    char* word = strtok(text, " ,.-!?\n");
    while (word != NULL) {
        word = tolower(word);
        add_word(word);
        word = strtok(NULL, " ,.-!?\n");
    }
}

void print_words() {
    word_node* node = head;
    while (node != NULL) {
        printf("%s: %d\n", node->word, node->count);
        node = node->next;
    }
}

int main() {
    char text[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas tincidunt nibh eget augue ultrices, sit amet mattis dui malesuada. Donec eget velit in ligula molestie consequat. Morbi euismod ante vitae purus dignissim, quis posuere urna tincidunt. In hac habitasse platea dictumst. Sed sed ante rutrum, ornare ipsum eu, ultricies tortor. Nulla ac ante commodo, efficitur massa ac, faucibus odio. Aenean in nunc nec dui dapibus tempor. Nulla facilisi. Suspendisse id tortor efficitur tortor blandit laoreet. Donec vitae sagittis sem. Integer eget venenatis augue. Nam sit amet nisl elementum, molestie libero sit amet, auctor urna. Nullam et metus non enim faucibus ullamcorper. Curabitur a mauris vitae dui placerat ultricies sit amet a elit. Sed sit amet ornare nibh, quis posuere nibh. Cras lacus quam, cursus sit amet hendrerit sit amet, hendrerit quis odio. Mauris mattis in libero ut pellentesque. Nulla facilisi. Praesent tristique augue id odio iaculis, quis eleifend sem hendrerit. Nunc ut sem a massa suscipit vulputate. Vestibulum ac nibh vel nunc posuere consectetur vel in ipsum. Sed quis auctor nibh. Integer vitae mauris faucibus, dictum tellus eget, sagittis odio. Maecenas eu urna non dui ultricies laoreet.";

    count_words(text);

    print_words();

    return 0;
}