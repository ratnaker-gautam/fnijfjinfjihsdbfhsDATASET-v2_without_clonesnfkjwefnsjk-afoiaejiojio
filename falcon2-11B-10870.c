//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct song {
    char title[50];
    char artist[50];
    int year;
    float rating;
} Song;

Song songs[100];
int numSongs = 0;

int main() {
    int choice;
    do {
        printf("1. Add song\n2. Delete song\n3. Display song list\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSong();
                break;
            case 2:
                deleteSong();
                break;
            case 3:
                displaySongList();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}

void addSong() {
    char title[50], artist[50];
    int year;
    float rating;

    printf("Enter song title: ");
    scanf("%s", title);

    printf("Enter song artist: ");
    scanf("%s", artist);

    printf("Enter song year: ");
    scanf("%d", &year);

    printf("Enter song rating (1-10): ");
    scanf("%f", &rating);

    Song newSong = {title, artist, year, rating};
    if (numSongs < 100) {
        songs[numSongs] = newSong;
        numSongs++;
        printf("Song added.\n");
    } else {
        printf("Library is full.\n");
    }
}

void deleteSong() {
    int index;

    printf("Enter song index to delete: ");
    scanf("%d", &index);

    if (index >= 0 && index < numSongs) {
        memmove(songs + index, songs + index + 1, (numSongs - index - 1) * sizeof(Song));
        numSongs--;
        printf("Song deleted.\n");
    } else {
        printf("Invalid index.\n");
    }
}

void displaySongList() {
    int i;

    printf("Song List:\n");
    for (i = 0; i < numSongs; i++) {
        printf("(%d) %s - %s (%d)\n", i + 1, songs[i].title, songs[i].artist, songs[i].year);
    }
}