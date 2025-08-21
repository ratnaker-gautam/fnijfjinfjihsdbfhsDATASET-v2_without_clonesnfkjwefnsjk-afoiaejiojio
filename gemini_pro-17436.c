//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a line
#define MAX_LINE_LENGTH 1024

// Define the maximum number of nested tags
#define MAX_NESTED_TAGS 10

// Define the different types of tags
typedef enum {
    TAG_OPEN,
    TAG_CLOSE,
    TAG_SELF_CLOSING
} TagType;

// Define the different states of the beautifier
typedef enum {
    STATE_OUTSIDE_TAG,
    STATE_INSIDE_TAG,
    STATE_INSIDE_ATTRIBUTE,
    STATE_INSIDE_VALUE
} State;

// Define the structure of a tag
typedef struct {
    TagType type;
    char *name;
    char **attributes;
    int num_attributes;
} Tag;

// Define the structure of the beautifier
typedef struct {
    char *input;
    char *output;
    int input_index;
    int output_index;
    State state;
    int nested_tags;
    Tag tags[MAX_NESTED_TAGS];
} Beautifier;

// Create a new beautifier
Beautifier *new_beautifier(char *input) {
    Beautifier *beautifier = malloc(sizeof(Beautifier));
    beautifier->input = input;
    beautifier->output = malloc(MAX_LINE_LENGTH);
    beautifier->input_index = 0;
    beautifier->output_index = 0;
    beautifier->state = STATE_OUTSIDE_TAG;
    beautifier->nested_tags = 0;
    return beautifier;
}

// Free a beautifier
void free_beautifier(Beautifier *beautifier) {
    free(beautifier->output);
    free(beautifier);
}

// Beautify the input HTML
char *beautify(Beautifier *beautifier) {
    // Loop through the input HTML
    while (beautifier->input[beautifier->input_index] != '\0') {
        // Get the current character
        char c = beautifier->input[beautifier->input_index];

        // Handle the current character
        switch (beautifier->state) {
            case STATE_OUTSIDE_TAG:
                // If the current character is a '<', start a new tag
                if (c == '<') {
                    beautifier->state = STATE_INSIDE_TAG;
                    beautifier->nested_tags++;
                    beautifier->tags[beautifier->nested_tags - 1].type = TAG_OPEN;
                    beautifier->tags[beautifier->nested_tags - 1].name = NULL;
                    beautifier->tags[beautifier->nested_tags - 1].attributes = NULL;
                    beautifier->tags[beautifier->nested_tags - 1].num_attributes = 0;
                }
                // Otherwise, output the current character
                else {
                    beautifier->output[beautifier->output_index++] = c;
                }
                break;
            case STATE_INSIDE_TAG:
                // If the current character is a '/', end the current tag
                if (c == '/') {
                    beautifier->state = STATE_OUTSIDE_TAG;
                    beautifier->nested_tags--;
                    beautifier->output[beautifier->output_index++] = '\n';
                    for (int i = 0; i < beautifier->nested_tags; i++) {
                        for (int j = 0; j < 2 * i + 2; j++) {
                            beautifier->output[beautifier->output_index++] = ' ';
                        }
                    }
                    beautifier->output[beautifier->output_index++] = '</';
                    beautifier->output[beautifier->output_index++] = beautifier->tags[beautifier->nested_tags].name;
                    beautifier->output[beautifier->output_index++] = '>';
                }
                // Otherwise, if the current character is a whitespace character, skip it
                else if (isspace(c)) {
                    // Do nothing
                }
                // Otherwise, start a new attribute
                else {
                    beautifier->state = STATE_INSIDE_ATTRIBUTE;
                    beautifier->tags[beautifier->nested_tags - 1].attributes = realloc(beautifier->tags[beautifier->nested_tags - 1].attributes, (beautifier->tags[beautifier->nested_tags - 1].num_attributes + 1) * sizeof(char *));
                    beautifier->tags[beautifier->nested_tags - 1].attributes[beautifier->tags[beautifier->nested_tags - 1].num_attributes] = malloc(MAX_LINE_LENGTH);
                    beautifier->tags[beautifier->nested_tags - 1].attributes[beautifier->tags[beautifier->nested_tags - 1].num_attributes][0] = '\0';
                    beautifier->tags[beautifier->nested_tags - 1].attributes[beautifier->tags[beautifier->nested_tags - 1].num_attributes][1] = '\0';
                    beautifier->tags[beautifier->nested_tags - 1].num_attributes++;
                    beautifier->output[beautifier->output_index++] = ' ';
                    beautifier->output[beautifier->output_index++] = c;
                }
                break;
            case STATE_INSIDE_ATTRIBUTE:
                // If the current character is a whitespace character, skip it
                if (isspace(c)) {
                    // Do nothing
                }
                // Otherwise, if the current character is an '=', start a new value
                else if (c == '=') {
                    beautifier->state = STATE_INSIDE_VALUE;
                    beautifier->output[beautifier->output_index++] = c;
                }
                // Otherwise, add the current character to the current attribute
                else {
                    strcat(beautifier->tags[beautifier->nested_tags - 1].attributes[beautifier->tags[beautifier->nested_tags - 1].num_attributes - 1], &c);
                    beautifier->output[beautifier->output_index++] = c;
                }
                break;
            case STATE_INSIDE_VALUE:
                // If the current character is a whitespace character, skip it
                if (isspace(c)) {
                    // Do nothing
                }
                // Otherwise, if the current character is a '"', end the current value
                else if (c == '"') {
                    beautifier->state = STATE_INSIDE_ATTRIBUTE;
                    beautifier->output[beautifier->output_index++] = c;
                }
                // Otherwise, add the current character to the current value
                else {
                    strcat(beautifier->tags[beautifier->nested_tags - 1].attributes[beautifier->tags[beautifier->nested_tags - 1].num_attributes - 1], &c);
                    beautifier->output[beautifier->output_index++] = c;
                }
                break;
        }

        // Increment the input index
        beautifier->input_index++;
    }

    // Null-terminate the output string
    beautifier->output[beautifier->output_index] = '\0';

    // Return the beautified output
    return beautifier->output;
}

// Main function
int main() {
    // Get the input HTML from the user
    char *input = malloc(MAX_LINE_LENGTH);
    printf("Enter the HTML to beautify:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Create a new beautifier
    Beautifier *beautifier = new_beautifier(input);

    // Beautify the input HTML
    char *output = beautify(beautifier);

    // Print the beautified output
    printf("Beautified HTML:\n%s", output);

    // Free the beautifier
    free_beautifier(beautifier);

    // Free the input HTML
    free(input);

    // Free the beautified output
    free(output);

    return 0;
}