//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct sentence_t {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence_t;

int main(int argc, char *argv[]) {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    int num_sentences = 0;
    sentence_t sentences[MAX_SENTENCES];

    char line[MAX_SENTENCE_LENGTH];
    while (fgets(line, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (num_sentences >= MAX_SENTENCES) {
            printf("Error: Maximum number of sentences exceeded.\n");
            fclose(input_file);
            return 1;
        }

        int sentence_length = strlen(line);
        if (sentence_length > MAX_SENTENCE_LENGTH) {
            printf("Error: Sentence exceeds maximum length.\n");
            fclose(input_file);
            return 1;
        }

        strcpy(sentences[num_sentences].text, line);
        sentences[num_sentences].length = sentence_length;
        num_sentences++;
    }

    fclose(input_file);

    int num_keywords = 0;
    char keywords[MAX_SENTENCE_LENGTH];
    printf("Enter keywords separated by spaces: ");
    scanf("%s", keywords);

    int keyword_length = strlen(keywords);
    char *keywords_array[keyword_length];
    int i = 0;
    char *token = strtok(keywords, " ");
    while (token!= NULL) {
        keywords_array[i++] = token;
        token = strtok(NULL, " ");
    }

    int total_keyword_matches = 0;
    for (i = 0; i < num_sentences; i++) {
        int sentence_matches = 0;
        int j = 0;
        while (j < keyword_length && sentence_matches < MAX_SENTENCE_LENGTH) {
            int keyword_index = 0;
            while (keyword_index < keyword_length && j < MAX_SENTENCE_LENGTH) {
                int k = 0;
                while (k < sentences[i].length && j < MAX_SENTENCE_LENGTH) {
                    if (sentences[i].text[k] == keywords_array[keyword_index][j]) {
                        j++;
                    } else {
                        break;
                    }
                    k++;
                }
                if (j >= MAX_SENTENCE_LENGTH) {
                    break;
                }
                keyword_index++;
            }
            if (j >= MAX_SENTENCE_LENGTH) {
                break;
            }
            j++;
            sentence_matches++;
        }
        if (sentence_matches > 0) {
            printf("Sentence %d contains %d keyword(s).\n", i + 1, sentence_matches);
            total_keyword_matches += sentence_matches;
        }
    }

    printf("Total number of keyword matches: %d\n", total_keyword_matches);

    return 0;
}