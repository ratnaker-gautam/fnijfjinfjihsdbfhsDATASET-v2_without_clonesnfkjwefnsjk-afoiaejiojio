//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINKS 100

typedef struct {
    char url[MAX_LINE_LENGTH];
    char text[MAX_LINE_LENGTH];
} Link;

Link links[MAX_NUM_LINKS];
int num_links = 0;

void add_link(char *url, char *text) {
    if (num_links >= MAX_NUM_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        return;
    }

    strcpy(links[num_links].url, url);
    strcpy(links[num_links].text, text);
    num_links++;
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        printf("%s - %s\n", links[i].url, links[i].text);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *url, *text;

    printf("Enter the text:\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        url = strtok(line, " ");
        text = strtok(NULL, " ");

        if (url == NULL || text == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        add_link(url, text);
    }

    print_links();

    return 0;
}