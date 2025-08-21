//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_TAGS 10

typedef struct {
    char *name;
    char *value;
} MetaTag;

int main() {
    MetaTag tags[MAX_TAGS];
    int numTags = 0;

    char *html = "<html>\n"
                  "<head>\n"
                  "    <title>My Page</title>\n"
                  "    <meta name=\"description\" content=\"This is my page.\">\n"
                  "    <meta name=\"keywords\" content=\"page, my, website\">\n"
                  "</head>\n"
                  "<body>\n"
                  "    <h1>Welcome to my page!</h1>\n"
                  "</body>\n"
                  "</html>";

    char *start = html;
    char *end = NULL;

    while ((start = strstr(start, "<meta")) != NULL) {
        end = strchr(start, '>');
        if (end == NULL) {
            break;
        }

        int len = end - start;
        char *metaTag = malloc(len + 1);
        strncpy(metaTag, start, len);
        metaTag[len] = '\0';

        char *name = strstr(metaTag, "name=\"");
        if (name != NULL) {
            name += 6;
            char *endName = strchr(name, '"');
            if (endName != NULL) {
                int nameLen = endName - name;
                tags[numTags].name = malloc(nameLen + 1);
                strncpy(tags[numTags].name, name, nameLen);
                tags[numTags].name[nameLen] = '\0';
            }
        }

        char *content = strstr(metaTag, "content=\"");
        if (content != NULL) {
            content += 9;
            char *endContent = strchr(content, '"');
            if (endContent != NULL) {
                int contentLen = endContent - content;
                tags[numTags].value = malloc(contentLen + 1);
                strncpy(tags[numTags].value, content, contentLen);
                tags[numTags].value[contentLen] = '\0';
            }
        }

        numTags++;

        start = end + 1;
    }

    for (int i = 0; i < numTags; i++) {
        printf("Tag: %s\n", tags[i].name);
        printf("Value: %s\n\n", tags[i].value);
    }

    return 0;
}