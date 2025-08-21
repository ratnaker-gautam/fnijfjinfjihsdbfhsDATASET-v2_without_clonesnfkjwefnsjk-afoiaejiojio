//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_SONGS 100
#define MAX_PLAYLISTS 10
#define MAX_PLAYLIST_SIZE 100

typedef struct {
    char title[50];
    char artist[50];
    int duration;
} Song;

typedef struct {
    char name[50];
    int num_songs;
    Song songs[MAX_PLAYLIST_SIZE];
} Playlist;

Playlist playlists[MAX_PLAYLISTS];
int num_playlists = 0;

void add_song(Song song) {
    int i;
    for (i = 0; i < num_playlists; i++) {
        if (playlists[i].num_songs < MAX_PLAYLIST_SIZE) {
            playlists[i].songs[playlists[i].num_songs++] = song;
            return;
        }
    }
    printf("No more space in playlists.\n");
}

void *play_music(void *arg) {
    int i, j;
    for (i = 0; i < num_playlists; i++) {
        for (j = 0; j < playlists[i].num_songs; j++) {
            printf("Playing %s by %s (%d seconds)\n", playlists[i].songs[j].title, playlists[i].songs[j].artist, playlists[i].songs[j].duration);
        }
    }
    return NULL;
}

int main() {
    int i, choice;
    char input[100];

    do {
        printf("1. Add song\n2. Play music\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter song title: ");
                scanf("%s", input);
                printf("Enter artist name: ");
                scanf("%s", input);
                printf("Enter duration (in seconds): ");
                scanf("%d", &((Song){.title = input,.artist = input,.duration = 0}).duration);
                add_song((Song){.title = input,.artist = input,.duration = 0});
                break;
            case 2:
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, play_music, NULL);
                pthread_join(thread_id, NULL);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}