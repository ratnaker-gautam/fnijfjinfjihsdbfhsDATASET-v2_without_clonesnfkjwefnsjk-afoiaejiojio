//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: recursive
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LEN 100
#define MAX_WORD_LEN 20

char * summarize_text(char * text, int start_idx, int end_idx, int max_line_len, int *total_lines) {
    char * summary = NULL;
    int line_idx = 0;
    char * token = strtok(text, " \t\n");
    int word_count = 0;

    while (token!= NULL) {
        if (strlen(token) > MAX_WORD_LEN) {
            token[MAX_WORD_LEN] = '\0';
        }
        word_count++;
        if (line_idx >= max_line_len) {
            if (summary!= NULL) {
                summary[line_idx - 1] = '\0';
            }
            line_idx = 0;
        }
        if (line_idx >= max_line_len - 1) {
            line_idx++;
        }
        summary = realloc(summary, sizeof(char) * (line_idx + 1));
        summary[line_idx] = token;
        line_idx++;
        token = strtok(NULL, " \t\n");
    }

    if (summary!= NULL) {
        summary[line_idx] = '\0';
    }

    if (line_idx == 0) {
        free(summary);
        summary = NULL;
    }

    *total_lines = *total_lines + line_idx;
    return summary;
}

int main() {
    char text[] = "This is a sample text to be summarized. The text is quite long and contains multiple sentences.";
    int total_lines = 0;
    char * summary = summarize_text(text, 0, strlen(text), MAX_LINE_LEN, &total_lines);
    printf("Summary:\n%s\n", summary);
    printf("Total lines in summary: %d\n", total_lines);
    free(summary);
    return 0;
}