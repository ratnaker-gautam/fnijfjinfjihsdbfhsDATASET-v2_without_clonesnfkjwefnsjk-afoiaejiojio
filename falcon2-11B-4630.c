//Falcon2-11B DATASET v1.0 Category: Cat Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char *src;
    char *dst;
} pair;

pair pairs[MAX_LEN];
int num_pairs = 0;

int compare(const void *a, const void *b) {
    pair *p = (pair *) a;
    pair *q = (pair *) b;
    return strcmp(p->src, q->src);
}

void add_pair(const char *src, const char *dst) {
    pair p;
    p.src = strdup(src);
    p.dst = strdup(dst);
    pairs[num_pairs++] = p;
    qsort(pairs, num_pairs, sizeof(pair), compare);
}

void translator(const char *src, const char *dst) {
    char *word;
    for (word = strtok(src, " "); word!= NULL; word = strtok(NULL, " ")) {
        int i;
        for (i = 0; i < num_pairs; i++) {
            if (strcmp(pairs[i].src, word) == 0) {
                printf("%s\n", pairs[i].dst);
                break;
            }
        }
        if (i == num_pairs) {
            printf("Sorry, I do not know this word.\n");
        }
    }
}

int main() {
    add_pair("hello", "ciao");
    add_pair("world", "mondo");
    add_pair("hi", "ciao");
    add_pair("bye", "ciao");

    translator("hello world", "ciao mondo");
    translator("hi bye", "ciao ciao");

    return 0;
}