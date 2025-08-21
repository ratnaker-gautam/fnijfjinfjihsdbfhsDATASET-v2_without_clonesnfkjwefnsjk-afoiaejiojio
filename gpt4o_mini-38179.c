//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LEN 100
#define MAX_VAL_LEN 100
#define MAX_XML_LINE 256

typedef struct {
    char tag[MAX_TAG_LEN];
    char value[MAX_VAL_LEN];
} XmlElement;

// Oh what fun we're having here, let’s get started with our cheerful XML parser!
void parseXml(const char *filename) {
    FILE *file = fopen(filename, "r"); // Oh! Let's open our special XML file!
    if (!file) {
        printf("Oh no! Could not open file %s!\n", filename);
        return;
    }

    char line[MAX_XML_LINE];
    XmlElement element;

    while (fgets(line, sizeof(line), file)) {
        char *tag_start = strstr(line, "<"); // Let's search for the opening tag
        char *tag_end = strstr(line, ">");   // Now let's find the closing tag!

        if (tag_start && tag_end) {
            strncpy(element.tag, tag_start + 1, tag_end - tag_start - 1);
            element.tag[tag_end - tag_start - 1] = '\0'; // Null-terminate the tag
            printf("Found a tag: %s\n", element.tag); // Hooray! We found a tag!
            
            // Now, let's check if there's a value after the tag
            char *value_start = tag_end + 1;
            char *tag_close_start = strstr(value_start, "</");
            if (tag_close_start) {
                strncpy(element.value, value_start, tag_close_start - value_start);
                element.value[tag_close_start - value_start] = '\0'; // Null-terminate the value
                printf("This tag has a value: %s\n", element.value); // Yay! We found a value!
            } else {
                printf("Oh dear! No closing tag found for %s!\n", element.tag);
            }
        }
    }

    fclose(file); // Let's say goodbye to our file!
}

int main() {
    printf("Welcome to the Cheery XML Parser!\n");
    printf("Let's parse some marvelous XML!\n");
    const char *filename = "sample.xml"; // Let's assume we have a sample XML file ready for fun
    parseXml(filename);
    printf("Parsing is complete. Have a splendid day!\n");
    return 0; // Yay! We came to the end of our cheerful journey
}