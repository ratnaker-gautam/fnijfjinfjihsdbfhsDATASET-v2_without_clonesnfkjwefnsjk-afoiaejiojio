//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

#define MAX_LEN 1000

void translate_to_cat_language(const char *input, char *output) {
    int i, j = 0;
    
    for (i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case 'a':
                strcpy(&output[j], "meow");
                j += 4; // Length of "meow"
                break;
            case 'b':
                strcpy(&output[j], "purr");
                j += 4; // Length of "purr"
                break;
            case 'c':
                strcpy(&output[j], "hiss");
                j += 4; // Length of "hiss"
                break;
            default:
                output[j++] = input[i];
                break;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_LEN];
    char output[MAX_LEN * 4]; // Allocating more space for translated output
    
    printf("Welcome to Cat Language Translator! 🐱\n");
    printf("Enter your sentence: ");
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        translate_to_cat_language(input, output);
        
        printf("In Cat Language: %s\n", output);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }
    
    return 0;
}