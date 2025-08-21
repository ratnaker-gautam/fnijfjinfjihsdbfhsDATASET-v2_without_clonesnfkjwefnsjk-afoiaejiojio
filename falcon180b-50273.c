//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

//Structure for a music track
typedef struct {
    char title[100];
    char artist[100];
    int duration;
    int genre;
} Track;

//Structure for a playlist
typedef struct {
    int num_tracks;
    Track tracks[100];
} Playlist;

//Function to add a track to a playlist
void addTrack(Playlist *playlist, Track track) {
    playlist->num_tracks++;
    playlist->tracks[playlist->num_tracks-1] = track;
}

//Function to remove a track from a playlist
void removeTrack(Playlist *playlist, int index) {
    playlist->num_tracks--;
    for(int i=index;i<playlist->num_tracks;i++) {
        playlist->tracks[i] = playlist->tracks[i+1];
    }
}

//Function to print a playlist
void printPlaylist(Playlist playlist) {
    printf("Playlist:\n");
    for(int i=0;i<playlist.num_tracks;i++) {
        printf("Track %d:\n",i+1);
        printf("Title: %s\n",playlist.tracks[i].title);
        printf("Artist: %s\n",playlist.tracks[i].artist);
        printf("Duration: %d seconds\n",playlist.tracks[i].duration);
        printf("Genre: %d\n\n",playlist.tracks[i].genre);
    }
}

//Main function
int main() {
    Track track1 = {"Bohemian Rhapsody","Queen","360","Rock"};
    Track track2 = {"Stairway to Heaven","Led Zeppelin","420","Rock"};
    Track track3 = {"Billie Jean","Michael Jackson","240","Pop"};
    Track track4 = {"Thriller","Michael Jackson","360","Pop"};
    Track track5 = {"Shape of You","Ed Sheeran","210","Pop"};

    Playlist playlist = {0};
    addTrack(&playlist, track1);
    addTrack(&playlist, track2);
    addTrack(&playlist, track3);
    addTrack(&playlist, track4);
    addTrack(&playlist, track5);

    printPlaylist(playlist);

    removeTrack(&playlist, 2);
    removeTrack(&playlist, 4);

    printf("\nPlaylist after removing tracks:\n");
    printPlaylist(playlist);

    return 0;
}