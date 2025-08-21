//MISTRAL-7B DATASET v1.0 Category: Music Library Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <semaphore.h>
#include <pthread.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define HT_SIZE 101
#define HASH_FUNCTION(x) (abs(strtoul(x, NULL, 16) % HT_SIZE) + 1)
#define MAX_TITLE_LENGTH 100
#define MAX_ARTIST_LENGTH 50
#define MAX_ALBUM_LENGTH 50
#define MAX_GENRE_LENGTH 20
#define MAX_FILE_PATH_LENGTH 256
#define MAX_SIZE_LENGTH 20

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char artist[MAX_ARTIST_LENGTH];
    char album[MAX_ALBUM_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    char size[MAX_SIZE_LENGTH];
    char filepath[MAX_FILE_PATH_LENGTH];
} MusicFile;

typedef struct {
    MusicFile data;
    struct Node* next;
} Node;

typedef struct {
    Node** table;
    pthread_mutex_t lock;
} HashTable;

struct Node {
    MusicFile data;
    struct Node* next;
};

void strcpy_safely(char* dest, size_t dest_size, const char* src) {
    size_t len = strlen(src);
    if (len > dest_size - 1) {
        fprintf(stderr, "String too long!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(dest, src, dest_size);
    dest[dest_size - 1] = '\0';
}

void hash_table_init(HashTable* ht) {
    ht->table = calloc(HT_SIZE, sizeof(Node*));
    pthread_mutex_init(&ht->lock, NULL);
}

void hash_table_destroy(HashTable* ht) {
    Node** current = ht->table;
    for (size_t i = 0; i < HT_SIZE; ++i) {
        Node* node = current[i];
        while (node != NULL) {
            Node* next = node->next;
            free(node);
            node = next;
        }
    }
    free(ht->table);
    pthread_mutex_destroy(&ht->lock);
}

void hash_table_insert(HashTable* ht, const MusicFile* mf) {
    size_t hash = HASH_FUNCTION(mf->title);
    Node** slot = &ht->table[hash];
    Node* new_node = malloc(sizeof(Node));
    new_node->data = *mf;
    new_node->next = *slot;
    *slot = new_node;
}

Node* hash_table_search(const HashTable* ht, const char* title) {
    size_t hash = HASH_FUNCTION(title);
    Node* current = ht->table[hash];
    while (current != NULL && strcmp(current->data.title, title) != 0)
        current = current->next;
    return current;
}

void add_music_file(const HashTable* ht, const char* title, const char* artist, const char* album, const char* genre, const char* size, const char* filepath) {
    MusicFile mf = {0};
    strcpy_safely(mf.title, sizeof(mf.title), title);
    strcpy_safely(mf.artist, sizeof(mf.artist), artist);
    strcpy_safely(mf.album, sizeof(mf.album), album);
    strcpy_safely(mf.genre, sizeof(mf.genre), genre);
    strcpy_safely(mf.size, sizeof(mf.size), size);
    strcpy_safely(mf.filepath, sizeof(mf.filepath), filepath);
    pthread_mutex_lock(&ht->lock);
    hash_table_insert(ht, &mf);
    pthread_mutex_unlock(&ht->lock);
}

int main() {
    HashTable ht = {0};
    hash_table_init(&ht);

    add_music_file(&ht, "Bohemian Rhapsody", "Queen", "A Night at the Opera", "Rock", "5.44 MB", "/path/to/bohemian_rhapsody.mp3");
    add_music_file(&ht, "Another One Bites the Dust", "Queen", "The Game", "Disco", "4.91 MB", "/path/to/another_one_bites_the_dust.mp3");

    Node* node = hash_table_search(&ht, "Another One Bites the Dust");
    if (node != NULL) {
        printf("Found file: %s by %s\n", node->data.title, node->data.artist);
        printf("File path: %s\n", node->data.filepath);
    } else {
        printf("File not found!\n");
    }

    hash_table_destroy(&ht);
    return 0;
}