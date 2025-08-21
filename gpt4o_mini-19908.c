//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_FOCUS_SIZE 50

void sanitize_input(char *input) {
    char *ch = input;
    while (*ch != '\0') {
        if (*ch == '\n') {
            *ch = '\0';
            break;
        }
        ch++;
    }
}

void paranoid_strcpy(char *dest, const char *src, size_t dest_size) {
    if (strlen(src) >= dest_size) {
        fprintf(stderr, "Error: Source string is too large to copy!\n");
        exit(EXIT_FAILURE);
    }
    strcpy(dest, src);
}

void paranoid_strcat(char *dest, const char *src, size_t dest_size) {
    if (strlen(dest) + strlen(src) >= dest_size) {
        fprintf(stderr, "Error: Concatenated string is too large!\n");
        exit(EXIT_FAILURE);
    }
    strcat(dest, src);
}

void print_help() {
    printf("Usage: string_manipulation\n");
    printf("1. Enter a string to copy.\n");
    printf("2. Enter a string to concatenate.\n");
    printf("3. Type 'exit' to quit.\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char concat_focus[MAX_FOCUS_SIZE] = "Initial: ";
    
    print_help();
    
    while (1) {
        printf("\nEnter a string to copy (or 'exit' to quit): ");
        if (!fgets(input, sizeof(input), stdin)) {
            fprintf(stderr, "Error: Unexpected input error!\n");
            continue;
        }
        sanitize_input(input);
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting program safely...\n");
            break;
        }

        char copy_buffer[MAX_INPUT_SIZE];
        paranoid_strcpy(copy_buffer, input, sizeof(copy_buffer));
        printf("You copied: '%s'\n", copy_buffer);
        
        printf("Enter a string to concatenate: ");
        if (!fgets(input, sizeof(input), stdin)) {
            fprintf(stderr, "Error: Unexpected input error!\n");
            continue;
        }
        sanitize_input(input);
        
        paranoid_strcat(concat_focus, input, sizeof(concat_focus));
        
        printf("Concatenated string: '%s'\n", concat_focus);
    }
    
    return 0;
}