//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// XML Parser for C
void parseXML(char* xml_data) {
    char* tag_start = NULL;
    char* tag_end = NULL;
    char* text_start = NULL;
    char* text_end = NULL;

    // Find the start and end tags of the XML
    for (int i = 0; i < strlen(xml_data); i++) {
        if (xml_data[i] == '<' &&!isalnum(xml_data[i+1])) {
            tag_start = &xml_data[i+1];
            i++;
        }
        if (xml_data[i] == '>') {
            tag_end = &xml_data[i+1];
            i++;
        }
    }

    // Find the start and end text of the XML
    for (int i = tag_end - 1; i >= tag_start; i--) {
        if (xml_data[i] == '<') {
            text_start = &xml_data[i+1];
            i++;
        }
        if (xml_data[i] == '>') {
            text_end = &xml_data[i+1];
            break;
        }
    }

    // Print the tags and text of the XML
    printf("Start tag: %s\n", tag_start);
    printf("End tag: %s\n", tag_end);
    printf("Text: %s\n", text_start);

    // Clean up memory
    free(tag_start);
    free(tag_end);
    free(text_start);
    free(text_end);
}

int main() {
    char xml_data[] = "<?xml version='1.0' encoding='UTF-8'?><person><name>John</name><age>30</age></person>";
    parseXML(xml_data);
    return 0;
}