//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <time.h>

#define MAX_LINE_LENGTH 100
#define MAX_NUM_LINES 500

typedef struct {
    int line_num;
    char content[MAX_LINE_LENGTH];
} line_t;

void print_line(line_t line) {
    printf("\033[1;%dH", line.line_num); // Move cursor to line number
    printf("%s", line.content);
    fflush(stdout);
}

int main(int argc, char *argv[]) {
    FILE *file;
    int num_lines = 0;
    line_t lines[MAX_NUM_LINES];

    if (argc != 2) {
        printf("Usage: %s <ebook.txt>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    printf("\033[H\033[J"); // Clear terminal
    printf("------------------------\n");
    printf("| eBook Reader v1.0.0 |\n");
    printf("------------------------\n");

    while (num_lines < MAX_NUM_LINES && fgets(lines[num_lines].content, MAX_LINE_LENGTH, file)) {
        lines[num_lines].line_num = num_lines + 1;
        num_lines++;
    }

    fclose(file);

    for (int i = 0; i < num_lines; i++) {
        print_line(lines[i]);
        usleep(150 * 1000); // Pause for a moment between lines
    }

    printf("\nPress any key to exit...");
    getchar();

    return EXIT_SUCCESS;
}