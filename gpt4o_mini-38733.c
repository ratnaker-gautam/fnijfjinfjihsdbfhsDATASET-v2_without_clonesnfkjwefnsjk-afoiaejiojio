//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINKS 1000
#define URL_LENGTH 2048

typedef struct {
    char urls[MAX_LINKS][URL_LENGTH];
    int count;
} LinkList;

void initialize_link_list(LinkList *linkList) {
    linkList->count = 0;
}

void add_link(LinkList *linkList, const char *url) {
    if (linkList->count < MAX_LINKS) {
        strncpy(linkList->urls[linkList->count], url, URL_LENGTH);
        linkList->count++;
    } else {
        printf("Maximum links reached!\n");
    }
}

void display_links(const LinkList *linkList) {
    printf("Found Links (%d):\n", linkList->count);
    for (int i = 0; i < linkList->count; i++) {
        printf("%s\n", linkList->urls[i]);
    }
}

char *get_webpage_content() {
    // Simulate fetching content from a webpage
    return "<html><head><title>Sample Page</title></head>"
           "<body><a href='http://example.com'>Example</a>"
           "<a href='http://another-example.com'>Another Example</a></body></html>";
}

void parse_links(const char *html_content, LinkList *linkList) {
    const char *anchor_start = "<a href='";
    const char *anchor_end = "'>";

    const char *pos = html_content;
    while ((pos = strstr(pos, anchor_start)) != NULL) {
        pos += strlen(anchor_start);
        const char *end_pos = strstr(pos, anchor_end);
        if (end_pos != NULL) {
            int len = end_pos - pos;
            char url[URL_LENGTH];
            strncpy(url, pos, len);
            url[len] = '\0';  // Null terminate the string

            add_link(linkList, url);
            pos = end_pos + strlen(anchor_end);
        } else {
            break;
        }
    }
}

int main() {
    LinkList linkList;
    initialize_link_list(&linkList);

    printf("Fetching webpage content...\n");
    char *web_content = get_webpage_content();

    printf("Parsing links from the content.\n");
    parse_links(web_content, &linkList);
    
    display_links(&linkList);

    // Cleanup
    free(web_content);

    return 0;
}