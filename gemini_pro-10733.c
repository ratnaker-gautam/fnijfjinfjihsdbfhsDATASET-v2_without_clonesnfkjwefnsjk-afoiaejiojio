//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

struct TrieNode {
    struct TrieNode *children[26];
    int is_word;
};

struct Trie {
    struct TrieNode *root;
};

struct Trie *create_trie() {
    struct Trie *trie = malloc(sizeof(struct Trie));
    trie->root = malloc(sizeof(struct TrieNode));
    for (int i = 0; i < 26; i++) {
        trie->root->children[i] = NULL;
    }
    trie->root->is_word = 0;
    return trie;
}

void insert_word(struct Trie *trie, char *word) {
    int len = strlen(word);
    struct TrieNode *curr = trie->root;
    for (int i = 0; i < len; i++) {
        int index = word[i] - 'a';
        if (curr->children[index] == NULL) {
            curr->children[index] = malloc(sizeof(struct TrieNode));
            for (int j = 0; j < 26; j++) {
                curr->children[index]->children[j] = NULL;
            }
            curr->children[index]->is_word = 0;
        }
        curr = curr->children[index];
    }
    curr->is_word = 1;
}

int search_word(struct Trie *trie, char *word) {
    int len = strlen(word);
    struct TrieNode *curr = trie->root;
    for (int i = 0; i < len; i++) {
        int index = word[i] - 'a';
        if (curr->children[index] == NULL) {
            return 0;
        }
        curr = curr->children[index];
    }
    return curr->is_word;
}

void free_trie(struct Trie *trie) {
    free_trie_node(trie->root);
    free(trie);
}

void free_trie_node(struct TrieNode *node) {
    for (int i = 0; i < 26; i++) {
        if (node->children[i] != NULL) {
            free_trie_node(node->children[i]);
        }
    }
    free(node);
}

int main() {
    struct Trie *trie = create_trie();
    FILE *fp = fopen("dictionary.txt", "r");
    char word[MAX_WORD_LEN];
    while (fscanf(fp, "%s", word) != EOF) {
        insert_word(trie, word);
    }
    fclose(fp);

    char text[1000];
    printf("Enter text: ");
    scanf("%[^\n]", text);

    char *token = strtok(text, " ");
    while (token != NULL) {
        if (!search_word(trie, token)) {
            printf("%s is misspelled\n", token);
        }
        token = strtok(NULL, " ");
    }

    free_trie(trie);
    return 0;
}