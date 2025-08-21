//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: detailed
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SIZE 100

typedef struct {
    char name[50];
    char artist[50];
    char genre[20];
    char album[50];
    int duration;
} song;

typedef struct {
    char name[50];
    int num_songs;
    song songs[MAX_SIZE];
} playlist;

void add_song(song *s) {
    printf("Enter Song Name: ");
    scanf("%s", s->name);
    printf("Enter Song Artist: ");
    scanf("%s", s->artist);
    printf("Enter Song Genre: ");
    scanf("%s", s->genre);
    printf("Enter Song Album: ");
    scanf("%s", s->album);
    printf("Enter Song Duration: ");
    scanf("%d", &s->duration);
}

void add_playlist(playlist *p) {
    printf("Enter Playlist Name: ");
    scanf("%s", p->name);
    printf("Enter Number of Songs: ");
    scanf("%d", &p->num_songs);
}

void display_song(song s) {
    printf("\nSong Name: %s\n", s.name);
    printf("Song Artist: %s\n", s.artist);
    printf("Song Genre: %s\n", s.genre);
    printf("Song Album: %s\n", s.album);
    printf("Song Duration: %d seconds\n", s.duration);
}

void display_playlist(playlist p) {
    printf("\nPlaylist Name: %s\n", p.name);
    printf("Number of Songs: %d\n", p.num_songs);
    for(int i=0;i<p.num_songs;i++) {
        display_song(p.songs[i]);
    }
}

void main() {
    int choice;
    while(1) {
        printf("\nMusic Library Management System\n");
        printf("1. Add Song\n");
        printf("2. Add Playlist\n");
        printf("3. Display Playlist\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                song s;
                add_song(&s);
                printf("\nSong Added Successfully!\n");
                break;
            case 2:
                playlist p;
                add_playlist(&p);
                printf("\nPlaylist Added Successfully!\n");
                break;
            case 3:
                printf("\nEnter Playlist Name: ");
                scanf("%s", p.name);
                for(int i=0;i<p.num_songs;i++) {
                    display_song(p.songs[i]);
                }
                break;
            case 4:
                exit(0);
            default:
                printf("\nInvalid Choice! Please try again.\n");
        }
    }
}