//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 80
#define MAX_SENTENCES 100
#define SUMMARY_LENGTH 80

struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
};

struct summary {
    char text[SUMMARY_LENGTH];
    int length;
};

void read_sentences(struct sentence sentences[], int *num_sentences) {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    *num_sentences = 0;
    while (fgets(sentences[*num_sentences].text, MAX_SENTENCE_LENGTH, file)!= NULL) {
        sentences[*num_sentences].length = strlen(sentences[*num_sentences].text);
        (*num_sentences)++;
    }

    fclose(file);
}

void generate_summary(struct sentence sentences[], int num_sentences, struct summary *summary) {
    int i, j;
    int total_length = 0;

    // Initialize summary with first sentence
    strcpy(summary->text, sentences[0].text);
    summary->length = sentences[0].length;

    // Add more sentences to summary if it's shorter than desired length
    while (total_length < SUMMARY_LENGTH && num_sentences > 1) {
        int shortest_index = 0;
        for (i = 1; i < num_sentences; i++) {
            if (sentences[i].length < sentences[shortest_index].length) {
                shortest_index = i;
            }
        }

        strcat(summary->text, " ");
        strcat(summary->text, sentences[shortest_index].text);
        total_length += sentences[shortest_index].length + 1;
        num_sentences--;
    }

    // Truncate summary if it's too long
    if (total_length > SUMMARY_LENGTH) {
        summary->text[SUMMARY_LENGTH - 1] = '\0';
        summary->length = SUMMARY_LENGTH;
    }
}

void print_summary(struct summary summary) {
    printf("Summary: %s\n", summary.text);
    printf("Length: %d\n", summary.length);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s input_file\n", argv[0]);
        return 1;
    }

    struct sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    read_sentences(sentences, &num_sentences);

    struct summary summary;
    generate_summary(sentences, num_sentences, &summary);

    print_summary(summary);

    return 0;
}