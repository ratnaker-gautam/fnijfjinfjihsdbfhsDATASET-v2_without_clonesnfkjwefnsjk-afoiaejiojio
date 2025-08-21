//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_node {
    char word[MAX_WORD_LENGTH];
    int count;
    struct word_node* next;
};

struct word_node* hash_table[26];

void init_hash_table() {
    int i;
    for (i = 0; i < 26; i++) {
        hash_table[i] = NULL;
    }
}

int hash(char* word) {
    int hash_value = 0;
    int i;
    for (i = 0; i < strlen(word); i++) {
        hash_value += tolower(word[i]) - 'a';
    }
    return hash_value % 26;
}

void insert_word(char* word) {
    int index = hash(word);
    struct word_node* new_node = (struct word_node*) malloc(sizeof(struct word_node));
    new_node->word[0] = '\0';
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

int main() {
    char input_text[100000];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    FILE* input_file;
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }
    init_hash_table();
    while (fscanf(input_file, "%s", word)!= EOF) {
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
                break;
            }
        }
        strcpy(input_text + strlen(input_text), word);
        strcat(input_text, " ");
    }
    fclose(input_file);
    for (i = 0; i < strlen(input_text); i++) {
        if (isspace(input_text[i])) {
            input_text[i] = '\0';
        }
    }
    char* token = strtok(input_text, " ");
    while (token!= NULL) {
        insert_word(token);
        token = strtok(NULL, " ");
    }
    printf("Word\tFrequency\n");
    for (i = 0; i < 26; i++) {
        struct word_node* curr_node = hash_table[i];
        while (curr_node!= NULL) {
            printf("%s\t%d\n", curr_node->word, curr_node->count);
            curr_node = curr_node->next;
        }
    }
    return 0;
}