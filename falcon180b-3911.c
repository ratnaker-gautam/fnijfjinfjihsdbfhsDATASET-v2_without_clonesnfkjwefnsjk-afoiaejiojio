//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define NAME_SIZE 50
#define ARTIST_SIZE 50
#define GENRE_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    char artist[ARTIST_SIZE];
    char genre[GENRE_SIZE];
    int play_count;
} Song;

typedef struct {
    Song songs[MAX_SIZE];
    int num_songs;
} Playlist;

void add_song(Playlist *playlist) {
    if (playlist->num_songs == MAX_SIZE) {
        printf("Playlist is full.\n");
        return;
    }
    char input[100];
    printf("Enter song name: ");
    scanf("%s", input);
    strcpy(playlist->songs[playlist->num_songs].name, input);
    printf("Enter artist name: ");
    scanf("%s", input);
    strcpy(playlist->songs[playlist->num_songs].artist, input);
    printf("Enter genre: ");
    scanf("%s", input);
    strcpy(playlist->songs[playlist->num_songs].genre, input);
    playlist->num_songs++;
}

void remove_song(Playlist *playlist) {
    int i, choice;
    printf("Enter song index to remove: ");
    scanf("%d", &choice);
    for (i = choice; i < playlist->num_songs - 1; i++) {
        playlist->songs[i] = playlist->songs[i+1];
    }
    playlist->num_songs--;
}

void play_song(Playlist *playlist, int index) {
    printf("Playing %s by %s (%s)\n", playlist->songs[index].name, playlist->songs[index].artist, playlist->songs[index].genre);
    playlist->songs[index].play_count++;
}

void display_playlist(Playlist *playlist) {
    int i;
    for (i = 0; i < playlist->num_songs; i++) {
        printf("%d. %s by %s (%s) - Played %d times\n", i+1, playlist->songs[i].name, playlist->songs[i].artist, playlist->songs[i].genre, playlist->songs[i].play_count);
    }
}

int main() {
    Playlist playlist;
    playlist.num_songs = 0;
    int choice, index;
    while (1) {
        printf("\n1. Add song\n2. Remove song\n3. Play song\n4. Display playlist\n5. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_song(&playlist);
                break;
            case 2:
                remove_song(&playlist);
                break;
            case 3:
                printf("Enter song index to play: ");
                scanf("%d", &index);
                play_song(&playlist, index);
                break;
            case 4:
                display_playlist(&playlist);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}