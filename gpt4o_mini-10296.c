//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define FOOTER_TEXT "Powered by My C Plugin"

void append_footer(const char *filename);
void write_line(FILE *file, const char *line);
void insert_footer(FILE *file);
void handle_error(const char *message);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    append_footer(filename);

    return EXIT_SUCCESS;
}

void append_footer(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        handle_error("Could not open file for reading");
    }

    char temp_filename[] = "tempfile.html";
    FILE *temp_file = fopen(temp_filename, "w");
    if (!temp_file) {
        fclose(file);
        handle_error("Could not open tempfile for writing");
    }

    char line[MAX_LINE_LENGTH];
    int is_body_closed = 0;

    while (fgets(line, sizeof(line), file)) {
        // Check if the body tag is closed
        if (strstr(line, "</body>")) {
            is_body_closed = 1;
        }
        write_line(temp_file, line);
    }

    if (is_body_closed) {
        insert_footer(temp_file);
    } else {
        fprintf(stderr, "No </body> tag found in the HTML file.\n");
    }

    fclose(file);
    fclose(temp_file);

    // Replace original file with the updated temp file
    if (remove(filename) == 0) {
        if (rename(temp_filename, filename) != 0) {
            handle_error("Error renaming temp file to original file");
        }
    } else {
        handle_error("Error deleting the original file");
    }
}

void write_line(FILE *file, const char *line) {
    fprintf(file, "%s", line);
}

void insert_footer(FILE *file) {
    fprintf(file, "<footer>\n");
    fprintf(file, "  <p>%s</p>\n", FOOTER_TEXT);
    fprintf(file, "</footer>\n");
    fprintf(file, "</body>\n");
    fprintf(file, "</html>\n");
}

void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}