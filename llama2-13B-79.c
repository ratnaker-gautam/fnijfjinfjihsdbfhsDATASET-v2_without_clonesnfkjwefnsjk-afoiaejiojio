//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to hold the HTML elements and their properties
typedef struct {
    char *name;    // Element name
    char *content; // Element content
    int indents;   // Indentation level
} html_element_t;

// Function to parse the HTML code and generate a beautified version
void html_beautify(char *input_html) {
    // Initialize the HTML elements and their properties
    html_element_t *elements = NULL;
    int num_elements = 0;

    // Tokenize the HTML code into individual elements
    char *token = strtok(input_html, " ");
    while (token != NULL && token != "\0") {
        // Check if the token is a start tag
        if (strncmp(token, "<", 1) == 0) {
            // Parse the start tag and add the element to the list
            html_element_t *new_element = malloc(sizeof(html_element_t));
            new_element->name = token + 1; // Skip the '<' character
            new_element->content = strtok(NULL, ">");
            new_element->indents = 0;
            elements = realloc(elements, (num_elements + 1) * sizeof(html_element_t));
            elements[num_elements++] = *new_element;
        }
        // Check if the token is an end tag
        else if (strncmp(token, "</", 2) == 0) {
            // Find the corresponding start tag and adjust its indents
            int i;
            for (i = 0; i < num_elements; i++) {
                if (strcmp(elements[i].name, token + 2) == 0) {
                    elements[i].indents -= 1;
                    break;
                }
            }
            if (i == num_elements) {
                printf("Warning: End tag not found: %s\n", token + 2);
            }
        }
        // Check if the token is a text node
        else {
            // Add the text node to the current element's content
            if (elements[num_elements - 1].content != NULL) {
                char *new_content = realloc(elements[num_elements - 1].content, strlen(elements[num_elements - 1].content) + strlen(token) + 1);
                strcat(new_content, token);
                elements[num_elements - 1].content = new_content;
            } else {
                elements[num_elements - 1].content = token;
            }
        }
        token = strtok(NULL, " ");
    }

    // Generate the beautified HTML code
    char *out = NULL;
    int out_len = 0;
    for (int i = 0; i < num_elements; i++) {
        // Indent the current element based on its indentation level
        int indents = elements[i].indents * 4;
        char *indents_str = "";
        for (int j = 0; j < indents; j++) {
            indents_str = strcat(indents_str, "    ");
        }

        // Output the start tag
        out = strcat(out, "<");
        out = strcat(out, elements[i].name);
        out = strcat(out, " ");

        // Output the attributes
        if (elements[i].content != NULL) {
            out = strcat(out, "content=\"");
            out = strcat(out, elements[i].content);
            out = strcat(out, "\"");
        }

        // Output the end tag
        out = strcat(out, ">");

        // Output the content of the current element
        if (elements[i].content != NULL) {
            out = strcat(out, indents_str);
            out = strcat(out, elements[i].content);
            out = strcat(out, "\n");
        }

        // Increment the indentation level for the next element
        elements[i].indents++;
    }

    // Output the end of the document tag
    out = strcat(out, "</html>");

    // Print the beautified HTML code
    printf("%s\n", out);
}

int main() {
    char input_html[] = "<html><body><p>Hello, <b>world</b>!</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";
    html_beautify(input_html);
    return 0;
}