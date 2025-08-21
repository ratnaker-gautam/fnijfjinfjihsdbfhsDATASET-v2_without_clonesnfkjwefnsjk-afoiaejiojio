//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODE_LENGTH 12

typedef struct {
    char ch;
    int freq;
    char code[MAX_CODE_LENGTH];
} Node;

void init_tree(Node tree[MAX_CHARS]) {
    int i;
    for (i = 0; i < MAX_CHARS; i++) {
        tree[i].freq = 0;
        tree[i].code[0] = '\0';
    }
}

void build_tree(char text[], int n, Node tree[MAX_CHARS]) {
    int i;
    for (i = 0; i < n; i++) {
        if (tree[text[i]].freq == 0) {
            strcpy(tree[text[i]].code, "");
        }
        tree[text[i]].freq++;
    }
    int count = 0;
    for (i = 0; i < MAX_CHARS; i++) {
        if (tree[i].freq > 0) {
            printf("%c %d\n", i, tree[i].freq);
            count++;
        }
    }
    printf("\nTotal characters: %d\n", count);
}

void encode(char text[], int n, Node tree[MAX_CHARS], FILE *fp) {
    int i;
    for (i = 0; i < n; i++) {
        fprintf(fp, "%s", tree[text[i]].code);
    }
}

void decode(Node tree[MAX_CHARS], FILE *fp) {
    char ch;
    while ((ch = fgetc(fp))!= EOF) {
        printf("%c", ch);
    }
}

int main() {
    char text[1000];
    printf("Enter the text to compress: ");
    fgets(text, sizeof(text), stdin);
    int n = strlen(text);

    Node tree[MAX_CHARS];
    init_tree(tree);

    build_tree(text, n, tree);

    FILE *fp;
    fp = fopen("compressed_text.txt", "wb");

    encode(text, n, tree, fp);

    fclose(fp);

    printf("\nCompression completed.\n");

    return 0;
}