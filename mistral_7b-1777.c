//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LENGTH 1024

#ifdef PROTECTED_BUILD
#define STRINGIFY(x) #x
#define XSTR(x) STRINGIFY(x)
const char *obfuscated_function_names[] = {
    XSTR(read_file), XSTR(display_text), XSTR(main), XSTR(protect_me), XSTR(exit_program)
};
#endif

void protect_me(void) {
#ifdef PROTECTED_BUILD
    if (strlen(__FILE__) > 20 || strstr(__FILE__, "unprotected.c") || strstr(__FILE__, "example.c")) {
        puts("Access denied. This program is protected.");
        exit(1);
    }
#endif
}

void read_file(const char *filename) {
    FILE *file;
    char buffer[MAX_LENGTH];
    size_t bytes_read;

    protect_me();

    file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        puts(buffer);
    }

    fclose(file);
}

void display_text(const char *text) {
    size_t length = strlen(text);
    size_t i;

    for (i = 0; i < length; ++i) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            putchar(text[i] + 3);
        } else {
            putchar(text[i]);
        }
    }

    putchar('\n');
}

int main(int argc, char *argv[]) {
    protect_me();

    if (argc != 2) {
        puts("Usage: cebook_reader <filename>");
        return 1;
    }

    read_file(argv[1]);

#ifdef PROTECTED_BUILD
    for (int i = 0; i < 5; ++i) {
        display_text(obfuscated_function_names[i]);
    }
#endif

    return 0;
}