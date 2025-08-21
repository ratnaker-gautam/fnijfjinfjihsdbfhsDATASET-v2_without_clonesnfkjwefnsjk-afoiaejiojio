//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_WORD_LENGTH 20

struct TrieNode {
    char letter;
    struct TrieNode* children[26];
    int isWord;
};

struct TrieNode* createNode(char letter) {
    struct TrieNode* node = malloc(sizeof(struct TrieNode));
    node->letter = letter;
    for (int i = 0; i < 26; i++) {
        node->children[i] = NULL;
    }
    node->isWord = 0;
    return node;
}

void insertWord(struct TrieNode* root, char* word) {
    struct TrieNode* node = root;
    int i = 0;
    while (word[i] != '\0') {
        int index = word[i] - 'a';
        if (node->children[index] == NULL) {
            node->children[index] = createNode(word[i]);
        }
        node = node->children[index];
        i++;
    }
    node->isWord = 1;
}

int searchWord(struct TrieNode* root, char* word) {
    struct TrieNode* node = root;
    int i = 0;
    while (word[i] != '\0') {
        int index = word[i] - 'a';
        if (node->children[index] == NULL) {
            return 0;
        }
        node = node->children[index];
        i++;
    }
    return node->isWord;
}

void suggestWords(struct TrieNode* root, char* word) {
    struct TrieNode* node = root;
    int i = 0;
    while (word[i] != '\0') {
        int index = word[i] - 'a';
        if (node->children[index] == NULL) {
            return;
        }
        node = node->children[index];
        i++;
    }
    printWords(node, word);
}

void printWords(struct TrieNode* root, char* word) {
    if (root->isWord) {
        printf("%s\n", word);
    }
    for (int i = 0; i < 26; i++) {
        if (root->children[i] != NULL) {
            char newWord[MAX_WORD_LENGTH];
            strcpy(newWord, word);
            newWord[strlen(word)] = root->children[i]->letter;
            newWord[strlen(word) + 1] = '\0';
            printWords(root->children[i], newWord);
        }
    }
}

int main() {
    struct TrieNode* root = createNode(' ');
    insertWord(root, "Romeo");
    insertWord(root, "Juliet");
    insertWord(root, "Montague");
    insertWord(root, "Capulet");
    insertWord(root, "love");
    insertWord(root, "hate");
    insertWord(root, "tragedy");
    insertWord(root, "comedy");

    char word[MAX_WORD_LENGTH];
    printf("Enter a word: ");
    scanf("%s", word);

    if (searchWord(root, word)) {
        printf("%s is a valid word.\n", word);
    } else {
        printf("%s is not a valid word.\n", word);
        printf("Suggestions:\n");
        suggestWords(root, word);
    }

    return 0;
}