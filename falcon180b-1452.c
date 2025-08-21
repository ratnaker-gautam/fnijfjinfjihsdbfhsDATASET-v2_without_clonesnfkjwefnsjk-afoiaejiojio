//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct {
    char title[80];
    char artist[80];
    char album[80];
    char genre[80];
    int year;
    int length;
} Song;

void readSongs(Song songs[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("songs.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(songs[i].title, line);
        strcpy(songs[i].artist, line);
        strcpy(songs[i].album, line);
        strcpy(songs[i].genre, line);
        songs[i].year = 0;
        songs[i].length = 0;
        i++;
    }

    fclose(fp);
}

void writeSongs(Song songs[]) {
    FILE *fp;
    int i;

    fp = fopen("songs.txt", "w");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    for (i = 0; i < MAX_SONGS; i++) {
        if (songs[i].title[0]!= '\0') {
            fprintf(fp, "%s\n%s\n%s\n%s\n%d\n%d\n", songs[i].title, songs[i].artist, songs[i].album, songs[i].genre, songs[i].year, songs[i].length);
        }
    }

    fclose(fp);
}

void searchSongs(Song songs[], char search[]) {
    int i;

    for (i = 0; i < MAX_SONGS; i++) {
        if (strstr(songs[i].title, search)!= NULL || strstr(songs[i].artist, search)!= NULL || strstr(songs[i].album, search)!= NULL || strstr(songs[i].genre, search)!= NULL) {
            printf("%s\n", songs[i].title);
        }
    }
}

int main() {
    Song songs[MAX_SONGS];

    readSongs(songs);
    writeSongs(songs);

    char search[80];
    printf("Enter search query: ");
    scanf("%s", search);

    searchSongs(songs, search);

    return 0;
}