//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: energetic
// Buckle up, syntax ninjas! Prepare for a wild ride into C's parsing playground with this electrifying example.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Define our parsing targets: a sizzling array of strings.
    char* code[] = {
        "int main() { printf(\"Hello, world!\n\"); }",
        "int x = 10; if (x > 5) { printf(\"X is big!\n\"); }",
        "while (x--) { printf(\"Looping away!\n\"); }",
        "char* str = \"This is a string\"; printf(\"%s\n\", str);",
        "struct Point { int x; int y; }; struct Point p = { .x = 3, .y = 4 };",
    };
    
    // Let's harness the power of strtok() to shred these strings into bite-sized tokens.
    char* token;
    for (int i = 0; i < 5; i++) {
        printf("Parsing code %d:\n", i + 1);
        
        // Split the string into individual tokens.
        token = strtok(code[i], " ");
        while (token != NULL) {
            printf("\tToken: %s\n", token);
            token = strtok(NULL, " ");
        }
        
        // Unleash the thunder! Identify and classify these tokens.
        char* token_types[] = {"Keyword", "Identifier", "Literal", "Operator", "Separator"};
        int token_count = 0;
        
        // Let's rock and rumble through the token buffet.
        token = strtok(code[i], " ");
        while (token != NULL) {
            int type = -1; // Let's start with an unknown type.
            
            // Check if it's a keyword.
            if (strcmp(token, "int") == 0 || strcmp(token, "if") == 0 || strcmp(token, "while") == 0) {
                type = 0;
            }
            // Maybe it's an identifier?
            else if (token[0] >= 'a' && token[0] <= 'z') {
                type = 1;
            }
            // Or perhaps a literal?
            else if (token[0] >= '0' && token[0] <= '9') {
                type = 2;
            }
            // How about an operator?
            else if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0) {
                type = 3;
            }
            // Or a mere separator?
            else if (strcmp(token, ";") == 0 || strcmp(token, ",") == 0) {
                type = 4;
            }
            
            // Reveal the secrets of each token.
            if (type != -1) {
                printf("\tToken Type: %s\n", token_types[type]);
                token_count++;
            }
            
            token = strtok(NULL, " ");
        }
        
        // Flaunt our triumphant token count.
        printf("\tTotal Tokens: %d\n\n", token_count);
    }
    
    return 0;
}