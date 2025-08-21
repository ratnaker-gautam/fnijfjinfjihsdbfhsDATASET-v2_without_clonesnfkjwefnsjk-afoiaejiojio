//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SONGS 100

typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    char genre[100];
    char file_path[200];
} Song;

void read_songs(Song songs[], int num_songs) {
    FILE *fp;
    char line[200];
    int i = 0;

    fp = fopen("songs.txt", "r");
    if (fp == NULL) {
        printf("Error: songs.txt not found!\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        int j = 0;
        char *token = strtok(line, ",");
        while (token!= NULL) {
            if (j == 0) {
                strcpy(songs[i].title, token);
            } else if (j == 1) {
                strcpy(songs[i].artist, token);
            } else if (j == 2) {
                strcpy(songs[i].album, token);
            } else if (j == 3) {
                strcpy(songs[i].genre, token);
            } else if (j == 4) {
                strcpy(songs[i].file_path, token);
            }
            j++;
            token = strtok(NULL, ",");
        }
        i++;
        if (i >= num_songs) {
            break;
        }
    }

    fclose(fp);
}

void print_songs(Song songs[], int num_songs) {
    for (int i = 0; i < num_songs; i++) {
        printf("Title: %s\nArtist: %s\nAlbum: %s\nGenre: %s\nFile Path: %s\n\n", songs[i].title, songs[i].artist, songs[i].album, songs[i].genre, songs[i].file_path);
    }
}

int main() {
    Song songs[MAX_SONGS];
    int num_songs = 0;

    read_songs(songs, MAX_SONGS);
    num_songs = MAX_SONGS;

    print_songs(songs, num_songs);

    return 0;
}