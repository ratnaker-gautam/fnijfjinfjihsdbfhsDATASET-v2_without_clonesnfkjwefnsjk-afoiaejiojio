//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char title[MAX_SIZE];
    char artist[MAX_SIZE];
    char album[MAX_SIZE];
    char genre[MAX_SIZE];
    int year;
} Music;

void readMusic(Music *music, FILE *file) {
    char line[MAX_SIZE];
    int i = 0;
    while (fgets(line, MAX_SIZE, file)!= NULL) {
        if (i == 0) {
            strcpy(music->title, line);
        }
        else if (i == 1) {
            strcpy(music->artist, line);
        }
        else if (i == 2) {
            strcpy(music->album, line);
        }
        else if (i == 3) {
            strcpy(music->genre, line);
        }
        else if (i == 4) {
            music->year = atoi(line);
        }
        i++;
    }
}

void printMusic(Music music) {
    printf("Title: %s\n", music.title);
    printf("Artist: %s\n", music.artist);
    printf("Album: %s\n", music.album);
    printf("Genre: %s\n", music.genre);
    printf("Year: %d\n", music.year);
}

int main() {
    Music music;
    FILE *file;
    file = fopen("music.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    readMusic(&music, file);
    printMusic(music);
    fclose(file);
    return 0;
}