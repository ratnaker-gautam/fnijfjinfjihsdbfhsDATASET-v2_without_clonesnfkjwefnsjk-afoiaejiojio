//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define WORD_LEN 20

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

typedef struct Node {
    WordCount data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(WordCount data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

int compareWords(const void* a, const void* b) {
    const char* word1 = *(char**)a;
    const char* word2 = *(char**)b;
    return strcmp(word1, word2);
}

void printWords(WordCount* words, int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void destroyNode(Node* node) {
    if (node == NULL) {
        return;
    }
    if (node->left!= NULL) {
        destroyNode(node->left);
    }
    if (node->right!= NULL) {
        destroyNode(node->right);
    }
    free(node);
}

int main() {
    FILE* file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    char line[WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    while (fgets(line, WORD_LEN, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many words.\n");
                    fclose(file);
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    Node* root = NULL;
    for (int i = 0; i < numWords; i++) {
        WordCount* word = &words[i];
        Node* node = root;
        while (node!= NULL) {
            int cmp = strcmp(node->data.word, word->word);
            if (cmp < 0) {
                node = node->right;
            } else if (cmp > 0) {
                node = node->left;
            } else {
                node->data.count += word->count;
                return;
            }
        }
        node = createNode(*word);
        if (root == NULL) {
            root = node;
        } else {
            Node* curr = root;
            while (curr->right!= NULL) {
                curr = curr->right;
            }
            curr->right = node;
        }
    }
    printWords(words, numWords);
    destroyNode(root);
    return 0;
}