//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// This is the main function, where the code starts
int main() {
    
    // Let's say we have a funny string
    char *funnyString = "I am a funny string, haha!";

    // We can print it out to see what it says
    printf("%s\n", funnyString);

    // Now we're going to pretend that we're a C compiler and parse this string
    
    // We start by defining some states for our parser
    enum States {
        START, IDENTIFIER, NUMBER, STRING, COMMENT, WHITESPACE
    };

    // And some tokens for what we find
    enum Tokens {
        TK_IDENTIFIER, TK_NUMBER, TK_STRING, TK_COMMENT, TK_WHITESPACE
    };

    // We'll start in the START state
    enum States state = START;
    
    // And we'll keep track of the current character
    char c;
    
    // Now we'll loop through the string character by character
    while ((c = *funnyString++) != '\0') {
        
        // Depending on the current state, we'll transition to a new state
        switch (state) {
            
            case START:
                // If we find a letter, we're in an IDENTIFIER
                if (isalpha(c)) {
                    state = IDENTIFIER;
                
                // If we find a digit, we're in a NUMBER
                } else if (isdigit(c)) {
                    state = NUMBER;
                
                // If we find a quote, we're in a STRING
                } else if (c == '"') {
                    state = STRING;
                
                // If we find a slash, we might be in a COMMENT
                } else if (c == '/') {
                    // We'll check the next character to see if it's a slash or an asterisk
                    char next = *funnyString;
                    if (next == '/') {
                        state = COMMENT;
                    } else if (next == '*') {
                        state = COMMENT;
                        // We'll skip the next character since it's part of the comment
                        funnyString++;
                    }
                
                // If we find whitespace, we're in WHITESPACE
                } else if (isspace(c)) {
                    state = WHITESPACE;
                }
                break;
            
            case IDENTIFIER:
                // We'll stay in IDENTIFIER as long as we find letters or digits
                if (isalpha(c) || isdigit(c)) {
                    state = IDENTIFIER;
                
                // Otherwise, we're done with the IDENTIFIER
                } else {
                    // We'll print out the IDENTIFIER we found
                    printf("Found IDENTIFIER: %s\n", funnyString - 1);
                    // And go back to the START state
                    state = START;
                }
                break;
            
            case NUMBER:
                // We'll stay in NUMBER as long as we find digits
                if (isdigit(c)) {
                    state = NUMBER;
                
                // Otherwise, we're done with the NUMBER
                } else {
                    // We'll print out the NUMBER we found
                    printf("Found NUMBER: %s\n", funnyString - 1);
                    // And go back to the START state
                    state = START;
                }
                break;
            
            case STRING:
                // We'll stay in STRING as long as we find characters that aren't quotes
                if (c != '"') {
                    state = STRING;
                
                // Otherwise, we're done with the STRING
                } else {
                    // We'll print out the STRING we found
                    printf("Found STRING: %s\n", funnyString - 1);
                    // And go back to the START state
                    state = START;
                }
                break;
            
            case COMMENT:
                // We'll stay in COMMENT as long as we find characters that aren't newlines
                if (c != '\n') {
                    state = COMMENT;
                
                // Otherwise, we're done with the COMMENT
                } else {
                    // We'll print out the COMMENT we found
                    printf("Found COMMENT: %s\n", funnyString - 1);
                    // And go back to the START state
                    state = START;
                }
                break;
            
            case WHITESPACE:
                // We'll stay in WHITESPACE as long as we find whitespace characters
                if (isspace(c)) {
                    state = WHITESPACE;
                
                // Otherwise, we're done with the WHITESPACE
                } else {
                    // We'll print out the WHITESPACE we found
                    printf("Found WHITESPACE: %s\n", funnyString - 1);
                    // And go back to the START state
                    state = START;
                }
                break;
        }
    }
    
    // And finally, we'll return 0 to indicate that everything went well
    return 0;
}