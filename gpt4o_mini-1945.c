//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_WORDS_PER_LINE 50
#define MAX_WORD_LENGTH 100

typedef struct {
    char line[MAX_WORD_LENGTH * MAX_WORDS_PER_LINE];
    int word_count;
} SummaryLine;

typedef struct {
    SummaryLine lines[MAX_LINES];
    int total_lines;
} Summary;

void initialize_summary(Summary *summary) {
    summary->total_lines = 0;
}

int count_words(const char *line) {
    int count = 0;
    const char *ptr = line;
    while (*ptr) {
        while (*ptr == ' ') ptr++;
        if (*ptr) count++;
        while (*ptr && *ptr != ' ') ptr++;
    }
    return count;
}

void add_line_to_summary(Summary *summary, const char *line) {
    if (summary->total_lines < MAX_LINES) {
        strcpy(summary->lines[summary->total_lines].line, line);
        summary->lines[summary->total_lines].word_count = count_words(line);
        summary->total_lines++;
    } else {
        printf("Maximum lines exceeded in summary!\n");
    }
}

void generate_summary(Summary *summary) {
    printf("\nGenerated Summary:\n");
    for (int i = 0; i < summary->total_lines; i++) {
        printf("Line %d (%d words): %s\n", i + 1, summary->lines[i].word_count, summary->lines[i].line);
    }
}

void read_lines_from_file(const char *file_name, Summary *summary) {
    FILE *file = fopen(file_name, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char buffer[MAX_WORD_LENGTH * MAX_WORDS_PER_LINE];
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        add_line_to_summary(summary, buffer);
    }

    fclose(file);
}

void display_menu() {
    printf("==== Text Summarizer ====\n");
    printf("1. Read from file\n");
    printf("2. Display summary\n");
    printf("3. Exit\n");
    printf("=========================\n");
}

int main() {
    Summary summary;
    initialize_summary(&summary);
    char file_name[100];

    int choice;
    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the filename to read: ");
                scanf("%s", file_name);
                read_lines_from_file(file_name, &summary);
                break;
            case 2:
                generate_summary(&summary);
                break;
            case 3:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}