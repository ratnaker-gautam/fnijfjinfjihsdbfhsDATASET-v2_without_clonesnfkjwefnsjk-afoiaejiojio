//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

void parse_xml(const char *xml) {
    const char *current = xml;
    char tag_name[MAX_TAG_NAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    
    while (*current) {
        // Skipping whitespace
        while (*current == ' ') current++;
        if (*current == '\0') break;

        // Looking for opening tag
        if (*current == '<') {
            current++; // move past '<'

            // Read tag name
            int i = 0;
            while (*current != '>' && *current != ' ' && *current != '\0' && i < MAX_TAG_NAME_LENGTH - 1) {
                tag_name[i++] = *current;
                current++;
            }
            tag_name[i] = '\0'; // null terminate the tag name

            // Skip past '>'
            while (*current != '>' && *current != '\0') current++;
            current++; // move past '>'

            // Read content until the next open tag or closing tag
            i = 0;
            while (*current != '<' && *current != '\0' && i < MAX_CONTENT_LENGTH - 1) {
                content[i++] = *current;
                current++;
            }
            content[i] = '\0'; // null terminate the content

            printf("Tag: <%s>\n", tag_name);
            printf("Content: \"%s\"\n", content);
        }
        // Skip to next character
        current++;
    }
}

int main() {
    const char *xml_data = "<greeting>Hello World</greeting><farewell>Goodbye</farewell>";

    printf("Parsing XML:\n%s\n", xml_data);
    parse_xml(xml_data);

    return 0;
}