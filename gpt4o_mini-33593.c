//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_WORDS 2048

void display_intro() {
    printf("\n");
    printf("******************************************\n");
    printf("*         CYBERPUNK WORD COUNT          *\n");
    printf("*        By The Neon Shaman 2099        *\n");
    printf("******************************************\n");
    printf("** Enter the path to your data fragment **\n");
    printf("******************************************\n");
}

int count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: Unable to open file %s\n", filename);
        return -1;
    }

    char buffer[MAX_BUFFER_SIZE];
    int word_count = 0;

    // Read the file line by line
    while (fgets(buffer, MAX_BUFFER_SIZE, file) != NULL) {
        char *token = strtok(buffer, " \n");
        while (token != NULL) {
            // Count the words; filtering out non-alphanumeric entries
            if (strlen(token) > 0 && (isalnum(token[0]) || token[0] == '@')) {
                word_count++;
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    return word_count;
}

void display_result(const char *filename, int word_count) {
    printf("\n");
    printf("******************************************\n");
    printf("*            ANALYSIS COMPLETE          *\n");
    printf("******************************************\n");
    printf("File Path: %s\n", filename);
    printf("Total Word Count: %d\n", word_count);
    printf("******************************************\n");
}

void display_error_message() {
    printf("        SYSTEM HACK FAILED!              \n");
    printf("------------------------------------------\n");
    printf("Check your syntax and try again.        \n");
    printf("Good luck, data runner.\n\n");
}

int main() {
    char filename[255];
    display_intro();
    
    // Get user input
    printf(">> ");
    fgets(filename, sizeof(filename), stdin);
    
    // Remove newline character from filename
    filename[strcspn(filename, "\n")] = 0;

    // Count words in the provided file
    int word_count = count_words(filename);
    
    // Check for errors
    if (word_count >= 0) {
        display_result(filename, word_count);
    } else {
        display_error_message();
    }
    
    // Final message
    printf("Stay sharp, and keep your code clean.\n");
    printf("******************************************\n\n");

    return 0;
}