//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define CAT_LANGUAGE "meow"

void print_welcome() {
    printf("---------------------------------------------------\n");
    printf("    Welcome to the C Cat Language Translator!    \n");
    printf("---------------------------------------------------\n");
    printf("This program will translate your human speech into Cat Language!\n");
    printf("Just type your message, and we will add a sprinkle of 'meow' magic!\n");
    printf("Type 'exit' to leave the enchanting world of Cat Language.\n");
    printf("---------------------------------------------------\n");
}

void translate_to_cat(const char *input, char *output) {
    int i = 0, j = 0;
    
    while (input[i] != '\0' && j < MAX_LENGTH - 1) {
        if (input[i] == ' ') {
            output[j++] = ' '; // Preserving spaces
        } else {
            output[j++] = input[i];
            // Adding Cat Language flavor after each character
            if (j < MAX_LENGTH - strlen(CAT_LANGUAGE) - 1) {
                strcat(output + j, CAT_LANGUAGE);  // Append 'meow'
                j += strlen(CAT_LANGUAGE);   
            }
        }
        i++;
    }
    output[j] = '\0'; // Null-terminate the translated output
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 2]; // To accommodate CAT language addition
    print_welcome();

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the newline character at the end, if present
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for visiting the C Cat Language Translator! Meow and goodbye!\n");
            break;
        }

        translate_to_cat(input, output);
        
        printf("In Cat Language: %s\n", output);
    }
    
    return 0;
}