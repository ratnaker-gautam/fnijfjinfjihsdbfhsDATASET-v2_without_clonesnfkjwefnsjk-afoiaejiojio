//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 100000

struct line {
    char text[MAX_LINE_LENGTH];
    int length;
};

int main() {
    FILE *file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    struct line lines[MAX_NUM_LINES];
    int num_lines = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lines[num_lines].length = strlen(line);
        strcpy(lines[num_lines].text, line);
        num_lines++;
    }

    fclose(file);

    printf("Total number of lines: %d\n", num_lines);

    printf("Longest line: %d characters\n", lines[0].length);
    printf("Shortest line: %d characters\n", lines[num_lines-1].length);

    printf("Average line length: %.2f characters\n", (float)lines[0].length / num_lines);

    printf("Top 10 most frequent words:\n");
    int word_counts[MAX_NUM_LINES];
    memset(word_counts, 0, sizeof(word_counts));

    for (int i = 0; i < num_lines; i++) {
        char *word = strtok(lines[i].text, " ");
        while (word!= NULL) {
            word_counts[i]++;
            word = strtok(NULL, " ");
        }
    }

    int max_count = word_counts[0];
    for (int i = 1; i < num_lines; i++) {
        if (word_counts[i] > max_count) {
            max_count = word_counts[i];
        }
    }

    for (int i = 0; i < num_lines; i++) {
        if (word_counts[i] == max_count) {
            printf("%s\n", lines[i].text);
        }
    }

    return 0;
}