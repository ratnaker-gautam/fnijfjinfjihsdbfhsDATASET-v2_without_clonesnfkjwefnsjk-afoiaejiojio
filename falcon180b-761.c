//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC_COLLECTION_SIZE 1000
#define MAX_MUSIC_NAME_LENGTH 100

typedef struct {
    char name[MAX_MUSIC_NAME_LENGTH];
    int genre;
    int year;
} Music;

Music musicCollection[MAX_MUSIC_COLLECTION_SIZE];
int musicCollectionSize = 0;

void addMusic(Music* music) {
    if (musicCollectionSize >= MAX_MUSIC_COLLECTION_SIZE) {
        printf("Error: Music collection is full.\n");
        return;
    }
    
    strcpy(musicCollection[musicCollectionSize].name, music->name);
    musicCollection[musicCollectionSize].genre = music->genre;
    musicCollection[musicCollectionSize].year = music->year;
    
    musicCollectionSize++;
}

void removeMusic(int index) {
    if (index >= 0 && index < musicCollectionSize) {
        musicCollectionSize--;
    } else {
        printf("Error: Invalid music index.\n");
    }
}

void playMusic(int index) {
    if (index >= 0 && index < musicCollectionSize) {
        printf("Playing %s\n", musicCollection[index].name);
    } else {
        printf("Error: Invalid music index.\n");
    }
}

void searchMusic(char* query) {
    int results = 0;
    
    for (int i = 0; i < musicCollectionSize; i++) {
        if (strstr(musicCollection[i].name, query)!= NULL) {
            printf("%d. %s\n", i+1, musicCollection[i].name);
            results++;
        }
    }
    
    if (results == 0) {
        printf("No results found.\n");
    }
}

int main() {
    Music myMusic = {"Bohemian Rhapsody", 1, 1975};
    addMusic(&myMusic);
    
    Music yourMusic = {"Stairway to Heaven", 2, 1971};
    addMusic(&yourMusic);
    
    playMusic(0);
    
    searchMusic("Bohemian");
    
    removeMusic(0);
    
    return 0;
}