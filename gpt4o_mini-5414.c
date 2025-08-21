//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_TAG_CONTENT 256
#define MAX_TAGS 100

typedef struct {
    char name[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
} XmlTag;

typedef struct {
    XmlTag tags[MAX_TAGS];
    int tagCount;
} XmlDocument;

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;  
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
}

void parse_xml(const char *xml, XmlDocument *doc) {
    const char *p = xml;
    char tagName[MAX_TAG_NAME], tagContent[MAX_TAG_CONTENT];
    int inTag = 0, isClosingTag = 0;

    doc->tagCount = 0;

    while (*p) {
        if (*p == '<') {
            inTag = 1;
            isClosingTag = (*(p + 1) == '/');

            if (isClosingTag) {
                p++; // Skip the '/'
            }
            p++; // Skip the '<'

            char *tagStart = tagName;
            while (*p && *p != '>') {
                *tagStart++ = *p++;
            }
            *tagStart = '\0';
            trim_whitespace(tagName);

            p++; // Skip the '>'

            if (!isClosingTag) {
                doc->tags[doc->tagCount].content[0] = '\0';  // Prepare for content
                strncpy(doc->tags[doc->tagCount].name, tagName, MAX_TAG_NAME);
                doc->tagCount++;
            }
        } else if (inTag) {
            char *contentStart = tagContent;
            while (*p && *p != '<') {
                *contentStart++ = *p++;
            }
            *contentStart = '\0';
            trim_whitespace(tagContent);

            if (strlen(tagContent) > 0 && !isClosingTag) {
                strncat(doc->tags[doc->tagCount - 1].content, tagContent, MAX_TAG_CONTENT);
            }

            if (*p == '<' && *(p + 1) == '/') {
                inTag = 0; // End the current tag
            }
        }
        p++;
    }
}

void print_xml_document(const XmlDocument *doc) {
    for (int i = 0; i < doc->tagCount; i++) {
        printf("Tag: %s\n", doc->tags[i].name);
        printf("Content: %s\n", doc->tags[i].content);
        printf("\n");
    }
}

int main() {
    const char *xml_data = 
        "<root>\n"
        "<child>Hello</child>\n"
        "<child>World</child>\n"
        "<item>\n"
        "<nested>Nested Item</nested>\n"
        "</item>\n"
        "</root>";

    XmlDocument document;
    parse_xml(xml_data, &document);
    print_xml_document(&document);

    return 0;
}