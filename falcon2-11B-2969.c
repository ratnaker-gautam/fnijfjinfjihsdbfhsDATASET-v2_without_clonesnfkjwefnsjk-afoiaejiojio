//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<limits.h>

void summarize(char *text) {
    char *words[100];
    int num_words = 0;

    char *word = strtok(text, " \t\n\r");
    while (word!= NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " \t\n\r");
    }

    char *summary[100];
    int num_summary = 0;
    int min_length = INT_MAX;

    for (int i = 0; i < num_words; i++) {
        int len = strlen(words[i]);
        if (len < min_length) {
            min_length = len;
        }
    }

    for (int i = 0; i < num_words; i++) {
        if (strlen(words[i]) == min_length) {
            summary[num_summary++] = words[i];
        }
    }

    int num_summary_words = num_summary;

    while (num_summary_words > 0) {
        int i;
        for (i = 0; i < num_summary_words - 1; i++) {
            if (strcmp(summary[i], summary[i + 1]) == 0) {
                num_summary_words--;
                i--;
                continue;
            }
            break;
        }
        if (i == 0) {
            break;
        }
        summary[i] = summary[num_summary_words - 1];
        num_summary_words--;
    }

    printf("Summary: %s\n", summary[0]);
}

int main() {
    char text[] = "This is a sample text for summarization. It contains multiple sentences and paragraphs. The goal is to summarize this text into a shorter version that captures the main ideas.";
    summarize(text);
    return 0;
}