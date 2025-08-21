//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC_TYPES 10
#define MAX_MUSIC_TITLES 100
#define MAX_SONGS 1000

typedef struct {
    char title[MAX_MUSIC_TITLES];
    int duration;
    int genre;
} Music;

typedef struct {
    char name[MAX_MUSIC_TYPES];
    Music music[MAX_SONGS];
    int num_songs;
} MusicLibrary;

void init_music_library(MusicLibrary* library) {
    library->num_songs = 0;
}

void add_song(MusicLibrary* library, char* title, int duration, int genre) {
    if (library->num_songs >= MAX_SONGS) {
        printf("Library is full.\n");
        return;
    }

    strcpy(library->music[library->num_songs].title, title);
    library->music[library->num_songs].duration = duration;
    library->music[library->num_songs].genre = genre;
    library->num_songs++;
}

void print_song_info(Music song) {
    printf("Title: %s\n", song.title);
    printf("Duration: %d seconds\n", song.duration);
    printf("Genre: %d\n", song.genre);
}

int main() {
    MusicLibrary library;
    init_music_library(&library);

    add_song(&library, "Bohemian Rhapsody", 240, 1);
    add_song(&library, "Stairway to Heaven", 540, 2);
    add_song(&library, "Imagine", 180, 3);

    int choice;
    while (1) {
        printf("1. Add song\n2. Print library\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char title[MAX_MUSIC_TITLES];
            int duration, genre;
            printf("Enter song title: ");
            scanf("%s", title);
            printf("Enter song duration (in seconds): ");
            scanf("%d", &duration);
            printf("Enter song genre (1 = rock, 2 = pop, 3 = classical): ");
            scanf("%d", &genre);
            add_song(&library, title, duration, genre);
            break;

        case 2:
            printf("Library:\n");
            for (int i = 0; i < library.num_songs; i++) {
                print_song_info(library.music[i]);
            }
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}