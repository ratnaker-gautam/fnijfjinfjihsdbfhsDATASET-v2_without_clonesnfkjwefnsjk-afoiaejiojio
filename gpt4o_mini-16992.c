//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_EBOOK_TITLE 50

typedef struct {
    char title[MAX_EBOOK_TITLE];
    FILE *file;
} Ebook;

Ebook* open_ebook(const char *filename) {
    Ebook *ebook = malloc(sizeof(Ebook));
    if (!ebook) {
        perror("Failed to allocate memory for Ebook");
        return NULL;
    }

    snprintf(ebook->title, MAX_EBOOK_TITLE, "%s", filename);
    
    ebook->file = fopen(filename, "r");
    if (!ebook->file) {
        perror("Failed to open ebook file");
        free(ebook);
        return NULL;
    }
    return ebook;
}

void close_ebook(Ebook *ebook) {
    if (ebook) {
        fclose(ebook->file);
        free(ebook);
    }
}

void display_line(char *line) {
    printf("%s\n", line);
}

void read_ebook(Ebook *ebook) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), ebook->file)) {
        display_line(line);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ebook_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    Ebook *ebook = open_ebook(argv[1]);
    if (!ebook) {
        return EXIT_FAILURE;
    }

    printf("Reading: %s\n", ebook->title);
    printf("=== Press 'q' to quit, 'n' for next page ===\n");

    int running = 1;
    while (running) {
        char command;
        printf("Command: ");
        command = getchar();
        
        // Clear the input buffer
        while (getchar() != '\n');

        switch (command) {
            case 'n':
                read_ebook(ebook);
                break;
            case 'q':
                running = 0;
                break;
            default:
                printf("Invalid command. Use 'n' to read next page or 'q' to quit.\n");
        }
    }

    close_ebook(ebook);
    return EXIT_SUCCESS;
}