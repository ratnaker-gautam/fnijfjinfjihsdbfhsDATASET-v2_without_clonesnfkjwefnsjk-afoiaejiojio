//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INITIAL_BUFFER_SIZE 128

typedef struct {
    char *buffer;
    size_t size;
    size_t capacity;
} TextEditor;

void init_editor(TextEditor *editor) {
    editor->capacity = INITIAL_BUFFER_SIZE;
    editor->size = 0;
    editor->buffer = (char *)malloc(editor->capacity * sizeof(char));
    if (editor->buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    editor->buffer[0] = '\0'; // Initialize with an empty string
}

void append_text(TextEditor *editor, const char *text) {
    size_t text_length = strlen(text);

    while (editor->size + text_length + 1 > editor->capacity) {
        editor->capacity *= 2;
        editor->buffer = realloc(editor->buffer, editor->capacity);
        if (editor->buffer == NULL) {
            perror("Failed to reallocate memory");
            exit(EXIT_FAILURE);
        }
    }

    strcpy(editor->buffer + editor->size, text);
    editor->size += text_length;
}

void delete_text(TextEditor *editor, size_t start, size_t length) {
    if (start + length > editor->size) {
        length = editor->size - start; // Adjust length if it goes out of bounds
    }
    memmove(editor->buffer + start, editor->buffer + start + length, editor->size - start - length);
    editor->size -= length;
    editor->buffer[editor->size] = '\0'; // Ensure null-termination
}

void display_text(const TextEditor *editor) {
    printf("Current Text:\n%s\n", editor->buffer);
}

void save_to_file(const TextEditor *editor, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }
    fwrite(editor->buffer, sizeof(char), editor->size, file);
    fclose(file);
    printf("Text saved to %s\n", filename);
}

void free_editor(TextEditor *editor) {
    free(editor->buffer);
}

int main() {
    TextEditor editor;
    init_editor(&editor);
    char command[MAX_LINE_LENGTH];
    char filename[MAX_LINE_LENGTH];

    printf("Simple Text Editor\n");
    printf("Commands: append <text>, delete <start> <length>, display, save <filename>, exit\n");

    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // Exit on input error
        }

        // Remove trailing newline
        command[strcspn(command, "\n")] = '\0';

        char *cmd = strtok(command, " ");
        if (cmd == NULL) {
            continue; // Skip empty commands
        }

        if (strcmp(cmd, "append") == 0) {
            char *text = strtok(NULL, "");
            if (text != NULL) {
                append_text(&editor, text);
            } else {
                fprintf(stderr, "No text provided for append.\n");
            }
        } else if (strcmp(cmd, "delete") == 0) {
            size_t start, length;
            if (sscanf(strtok(NULL, " "), "%zu", &start) == 1 &&
                sscanf(strtok(NULL, " "), "%zu", &length) == 1) {
                delete_text(&editor, start, length);
            } else {
                fprintf(stderr, "Usage: delete <start> <length>\n");
            }
        } else if (strcmp(cmd, "display") == 0) {
            display_text(&editor);
        } else if (strcmp(cmd, "save") == 0) {
            char *file_token = strtok(NULL, " ");
            if (file_token != NULL) {
                strcpy(filename, file_token);
                save_to_file(&editor, filename);
            } else {
                fprintf(stderr, "Usage: save <filename>\n");
            }
        } else if (strcmp(cmd, "exit") == 0) {
            break; // Exit the loop
        } else {
            fprintf(stderr, "Unknown command: %s\n", cmd);
        }
    }

    free_editor(&editor);
    return 0;
}