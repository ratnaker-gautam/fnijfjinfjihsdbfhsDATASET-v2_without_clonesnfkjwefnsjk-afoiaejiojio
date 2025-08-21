//Falcon-180B DATASET v1.0 Category: Database querying ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50
#define MAX_QUERY_LENGTH 200

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Document;

typedef struct {
    Document documents[MAX_WORDS];
    int num_documents;
} Database;

void initialize_database(Database *db) {
    db->num_documents = 0;
}

void add_document(Database *db, char *text) {
    Document *doc = &db->documents[db->num_documents];
    doc->num_words = 0;
    int word_index = 0;
    char *word = strtok(text, " ");
    while (word!= NULL) {
        if (word_index >= MAX_WORDS) {
            break;
        }
        strcpy(doc->words[word_index].word, word);
        doc->words[word_index].count = 1;
        word_index++;
        word = strtok(NULL, " ");
    }
    db->num_documents++;
}

void query_database(Database *db, char *query) {
    int num_results = 0;
    int max_results = 10;
    Document *results[MAX_WORDS];
    char *tokens[MAX_QUERY_LENGTH];
    int num_tokens = 0;
    char *token = strtok(query, " ");
    while (token!= NULL) {
        if (num_tokens >= MAX_QUERY_LENGTH) {
            break;
        }
        strcpy(tokens[num_tokens], token);
        num_tokens++;
        token = strtok(NULL, " ");
    }
    for (int i = 0; i < db->num_documents; i++) {
        int num_matches = 0;
        for (int j = 0; j < num_tokens; j++) {
            int word_index = 0;
            while (word_index < db->documents[i].num_words) {
                if (strcmp(db->documents[i].words[word_index].word, tokens[j]) == 0) {
                    num_matches++;
                    break;
                }
                word_index++;
            }
            if (num_matches < num_tokens) {
                break;
            }
        }
        if (num_matches == num_tokens) {
            if (num_results >= max_results) {
                break;
            }
            results[num_results] = &db->documents[i];
            num_results++;
        }
    }
    for (int i = 0; i < num_results; i++) {
        printf("Document %d: ", i + 1);
        for (int j = 0; j < results[i]->num_words; j++) {
            printf("%s ", results[i]->words[j].word);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    initialize_database(&db);
    add_document(&db, "The quick brown fox jumps over the lazy dog.");
    add_document(&db, "The lazy dog was not amused by the quick brown fox.");
    query_database(&db, "quick brown fox");
    return 0;
}