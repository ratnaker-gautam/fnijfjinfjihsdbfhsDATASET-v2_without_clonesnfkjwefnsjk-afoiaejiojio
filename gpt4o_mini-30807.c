//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME 100
#define MAX_BUFFER 1024

void print_usage() {
    printf("Ebook Reader - A text-based ebook reader implementation.\n");
    printf("Usage: ./ebook_reader <filename>\n");
}

void read_ebook(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char buffer[MAX_BUFFER];
    printf("\n----- Reading '%s' -----\n", filename);

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }

    fclose(file);
    printf("\n----- End of '%s' -----\n", filename);
}

void clear_screen() {
    const char *clear_command = "clear";
    system(clear_command);
}

void display_intro() {
    clear_screen();
    printf("Welcome to the Ebook Reader!\n");
    printf("Designed in the style of Ada Lovelace's pioneering spirit.\n");
    printf("You can read your eBooks in plain text format.\n\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return 1;
    }

    display_intro();
    read_ebook(argv[1]);

    printf("\nPress Enter to exit the reader...");
    getchar();
    return 0;
}