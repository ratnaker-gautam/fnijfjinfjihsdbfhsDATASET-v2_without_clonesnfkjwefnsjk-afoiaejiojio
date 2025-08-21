//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_SUMMARY_LENGTH 256
#define MAX_WORDS 100

struct Word {
    char text[MAX_TEXT_LENGTH];
    int count;
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void extract_words(char *text, struct Word *word_list, int *word_count) {
    char *token = strtok(text, " ,.!?;:\n");
    while (token != NULL) {
        to_lowercase(token);
        int found = 0;
        for (int i = 0; i < *word_count; i++) {
            if (strcmp(word_list[i].text, token) == 0) {
                word_list[i].count++;
                found = 1;
                break;
            }
        }
        if (!found && *word_count < MAX_WORDS) {
            strcpy(word_list[*word_count].text, token);
            word_list[*word_count].count = 1;
            (*word_count)++;
        }
        token = strtok(NULL, " ,.!?;:\n");
    }
}

void create_summary(struct Word *word_list, int word_count, char *summary) {
    srand(time(NULL));
    int index = rand() % word_count;
    snprintf(summary, MAX_SUMMARY_LENGTH, "From the realm of %s, the essence floats like dandelion seeds: ", word_list[index].text);

    for (int i = 0; i < 5; i++) {
        index = rand() % word_count;
        char temp[50];
        snprintf(temp, sizeof(temp), "%s, ", word_list[index].text);
        strcat(summary, temp);
    }
    strcat(summary, " and beyond, the thought drifts.");
}

int main() {
    char text[MAX_TEXT_LENGTH] = "In the vast infinite of a blue sky, the clouds whispered secrets of the ancient trees. "
                                  "The sun painted dreams upon the horizon and the stars danced in their silent symphony. "
                                  "Every word danced; each silence sang to the unending echoes of time. "
                                  "Where shadows lie, colors swirl like an unchained melody. "
                                  "Beauty resides within the chaos and chaos in the hearts of the beautiful.";
 
    struct Word word_list[MAX_WORDS];
    int word_count = 0;
    char summary[MAX_SUMMARY_LENGTH];

    extract_words(text, word_list, &word_count);
    create_summary(word_list, word_count, summary);

    printf("Original Text:\n%s\n\n", text);
    printf("Summary:\n%s\n", summary);

    return 0;
}