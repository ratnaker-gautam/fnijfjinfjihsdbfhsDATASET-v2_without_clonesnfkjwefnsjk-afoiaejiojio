//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 1000

typedef struct sentence {
    char text[MAX_SENTENCE_LENGTH];
    int length;
} sentence;

typedef struct summary {
    int num_sentences;
    sentence sentences[MAX_SENTENCES];
} summary;

void read_file(char *filename, summary *summary) {
    FILE *file;
    char line[MAX_SENTENCE_LENGTH];
    int sentence_count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int i = 0;
        while (i < strlen(line) && isspace(line[i])) {
            i++;
        }
        if (i < strlen(line)) {
            strcpy(summary->sentences[sentence_count].text, &line[i]);
            summary->sentences[sentence_count].length = strlen(summary->sentences[sentence_count].text);
            sentence_count++;
        }
    }

    fclose(file);
}

void generate_summary(summary *summary, int num_sentences) {
    int i;
    int total_sentence_length = 0;

    for (i = 0; i < summary->num_sentences && total_sentence_length < num_sentences * 70; i++) {
        if (summary->sentences[i].length > 0) {
            total_sentence_length += summary->sentences[i].length;
            printf("%s ", summary->sentences[i].text);
        }
    }

    if (total_sentence_length >= num_sentences * 70) {
        printf("\n");
    } else {
        while (total_sentence_length < num_sentences * 70) {
            printf(" ");
            total_sentence_length++;
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    summary input_summary;
    read_file(argv[1], &input_summary);

    int num_sentences = atoi(argv[2]);

    generate_summary(&input_summary, num_sentences);

    return 0;
}