//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1024

void remove_comment(char *str, int *index) {
    int len = strlen(str + *index);

    if (str[*index] == '*' && str[*index + 1] == '/') {
        while (*index < MAX_LEN && (str[*index] != '/' || str[*index + 1] != '*'))
            (*index)++;

        if (*index < MAX_LEN) {
            memmove(str + *index - len, str + *index, len + 1);
            (*index) -= len;
        }
    }
}

void beautify_tag(char *str, int *index) {
    int tag_start = *index;
    int tag_end = -1;

    while (*index < MAX_LEN) {
        if (str[*index] == '>') {
            tag_end = *index;
            break;
        }
        if (str[*index] == '/') {
            if (tag_end != -1 && str[tag_end - 1] == '>') {
                memmove(str + tag_start, str + tag_end + 1, tag_end - tag_start);
                memset(str + tag_end + 1, ' ', tag_end - (*index) - tag_start);
                (*index) += tag_end - tag_start;
                tag_start = *index;
                break;
            }
        }
        (*index)++;
    }

    if (tag_end != -1) {
        memmove(str + tag_start, str + tag_end + 1, tag_end - tag_start);
        memset(str + tag_end + 1, ' ', tag_end - tag_start);
        (*index) += tag_end - tag_start;
    }
}

int main(int argc, char *argv[]) {
    char html[MAX_LEN] = "";
    int index = 0;

    fgets(html + index, MAX_LEN - index, stdin);

    while (html[index] != '\0') {
        if (html[index] == '<') {
            remove_comment(&html, &index);
            beautify_tag(&html, &index);
        } else {
            index++;
        }
    }

    printf("%s", html);

    return 0;
}