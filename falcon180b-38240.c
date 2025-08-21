//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC_FILES 100
#define MAX_TITLE_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100
#define MAX_GENRE_LEN 100

typedef struct {
    char title[MAX_TITLE_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
    char genre[MAX_GENRE_LEN];
    int duration;
} MusicFile;

void initMusicFiles(MusicFile *musicFiles) {
    for (int i = 0; i < MAX_MUSIC_FILES; i++) {
        strcpy(musicFiles[i].title, "");
        strcpy(musicFiles[i].artist, "");
        strcpy(musicFiles[i].album, "");
        strcpy(musicFiles[i].genre, "");
        musicFiles[i].duration = 0;
    }
}

void printMusicFile(MusicFile musicFile) {
    printf("Title: %s\n", musicFile.title);
    printf("Artist: %s\n", musicFile.artist);
    printf("Album: %s\n", musicFile.album);
    printf("Genre: %s\n", musicFile.genre);
    printf("Duration: %d seconds\n", musicFile.duration);
}

int main() {
    MusicFile musicFiles[MAX_MUSIC_FILES];
    initMusicFiles(musicFiles);

    int numMusicFiles = 0;
    while (numMusicFiles < MAX_MUSIC_FILES) {
        printf("Enter music file information (press Enter to skip):\n");
        printf("Title: ");
        scanf(" %[^\n]", musicFiles[numMusicFiles].title);
        printf("Artist: ");
        scanf(" %[^\n]", musicFiles[numMusicFiles].artist);
        printf("Album: ");
        scanf(" %[^\n]", musicFiles[numMusicFiles].album);
        printf("Genre: ");
        scanf(" %[^\n]", musicFiles[numMusicFiles].genre);
        printf("Duration (in seconds): ");
        scanf("%d", &musicFiles[numMusicFiles].duration);
        numMusicFiles++;
    }

    printf("\nMusic library:\n");
    for (int i = 0; i < numMusicFiles; i++) {
        printMusicFile(musicFiles[i]);
    }

    return 0;
}