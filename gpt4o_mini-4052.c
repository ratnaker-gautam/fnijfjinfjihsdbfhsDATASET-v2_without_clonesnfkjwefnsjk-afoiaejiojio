//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LENGTH 100
#define MAX_TAG_VALUE_LENGTH 256

typedef enum {
    STATE_INIT,
    STATE_TAG_OPEN,
    STATE_TAG_CLOSE,
    STATE_TAG_CONTENT,
    STATE_TAG_END
} ParserState;

typedef struct {
    char name[MAX_TAG_NAME_LENGTH];
    char value[MAX_TAG_VALUE_LENGTH];
} XmlTag;

void parseXmlFile(const char *filename);
void trimWhitespace(char *str);
void printXmlTag(XmlTag *tag);

int main() {
    const char *filename = "example.xml"; 
    parseXmlFile(filename);
    return 0;
}

void parseXmlFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    ParserState state = STATE_INIT;
    XmlTag currentTag;
    char buffer[MAX_TAG_VALUE_LENGTH + MAX_TAG_NAME_LENGTH + 2] = {0}; // Buffer for reading lines

    while (fgets(buffer, sizeof(buffer), file)) {
        char *ptr = buffer;
        while (*ptr) {
            switch (state) {
                case STATE_INIT:
                    if (*ptr == '<') {
                        if (*(ptr + 1) == '/') {  // Closing tag
                            state = STATE_TAG_CLOSE;
                        } else {
                            state = STATE_TAG_OPEN;
                            ptr++;  // Move past '<'
                        }
                    }
                    ptr++;
                    break;

                case STATE_TAG_OPEN:  
                    sscanf(ptr, "%99[^>]", currentTag.name);  // Read tag name
                    trimWhitespace(currentTag.name);
                    state = STATE_TAG_CONTENT;
                    ptr += strlen(currentTag.name) + 1; // Move past the tag name
                    break;

                case STATE_TAG_CONTENT:
                    if (*ptr == '>') {
                        state = STATE_TAG_END; // We have reached end of open tag
                    } else {
                        strncat(currentTag.value, ptr, 1);  // Accumulate the tag content
                    }
                    ptr++;
                    break;

                case STATE_TAG_CLOSE:
                    if (*ptr == '>') {
                        printXmlTag(&currentTag);  // Print the captured tag data
                        memset(&currentTag, 0, sizeof(currentTag));  // Reset current tag
                        state = STATE_INIT; // Back to initial state for next tag
                    }
                    ptr++;
                    break;

                case STATE_TAG_END:
                    if (*ptr == '<') {
                        // If we have another tag, reset and start over
                        state = STATE_INIT;
                    }
                    ptr++;
                    break;

                default:
                    ptr++; // Safety - should not occur
                    break;
            }
        }
    }

    fclose(file);
}

void trimWhitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char) *str)) str++;
    if (*str == 0) return; // All spaces

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char) *end)) end--;
    *(end + 1) = '\0';
}

void printXmlTag(XmlTag *tag) {
    if (strlen(tag->name) > 0) {
        printf("Tag Name: %s\n", tag->name);
        printf("Tag Value: %s\n", tag->value);
        printf("----------------------\n");
    }
}