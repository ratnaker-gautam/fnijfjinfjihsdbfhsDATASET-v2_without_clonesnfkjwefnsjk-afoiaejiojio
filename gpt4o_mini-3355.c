//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_PLAYERS 5
#define MAX_WORD_LEN 100
#define MAX_INPUT_LEN 1000

typedef struct WordNode {
    char word[MAX_WORD_LEN];
    int count;
    struct WordNode* next;
} WordNode;

WordNode* head = NULL;
pthread_mutex_t lock;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void add_word(const char* word) {
    pthread_mutex_lock(&lock);
    
    WordNode* current = head;
    WordNode* prev = NULL;

    // Traverse the linked list to find the word
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            pthread_mutex_unlock(&lock);
            return;
        }
        prev = current;
        current = current->next;
    }

    // If word not found, add new node
    WordNode* newNode = (WordNode*)malloc(sizeof(WordNode));
    strncpy(newNode->word, word, MAX_WORD_LEN);
    newNode->count = 1;
    newNode->next = NULL;

    if (prev == NULL) {
        head = newNode; // Insert at the beginning
    } else {
        prev->next = newNode; // Insert at the end
    }

    pthread_mutex_unlock(&lock);
}

void* player_input(void* arg) {
    int player_id = *((int*)arg);
    char input[MAX_INPUT_LEN];

    printf("Player %d, enter your lines of text (type 'END' to finish):\n", player_id);

    while (1) {
        fgets(input, MAX_INPUT_LEN, stdin);
        if (strncmp(input, "END", 3) == 0) {
            break;
        }

        char* token = strtok(input, " \n");
        while (token != NULL) {
            char word[MAX_WORD_LEN];
            strncpy(word, token, MAX_WORD_LEN);
            to_lowercase(word);
            add_word(word);
            token = strtok(NULL, " \n");
        }
    }

    return NULL;
}

void print_word_frequencies() {
    pthread_mutex_lock(&lock);
    
    printf("\nWord Frequencies:\n");
    WordNode* current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
    
    pthread_mutex_unlock(&lock);
}

void free_list() {
    WordNode* current = head;
    WordNode* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
}

int main() {
    pthread_t players[MAX_PLAYERS];
    int player_ids[MAX_PLAYERS];

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_ids[i] = i + 1;
        pthread_create(&players[i], NULL, player_input, &player_ids[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    print_word_frequencies();
    
    free_list();
    
    pthread_mutex_destroy(&lock);
    return 0;
}