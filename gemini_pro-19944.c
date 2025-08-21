//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store details of a track
struct track {
    char title[50];
    char artist[50];
    char album[50];
    int year;
};

// Structure to store a list of tracks
struct track_list {
    struct track tracks[100];
    int num_tracks;
};

// Function to add a track to the playlist
void add_track(struct track_list *playlist, struct track track) {
    playlist->tracks[playlist->num_tracks] = track;
    playlist->num_tracks++;
}

// Function to display the playlist
void display_playlist(struct track_list *playlist) {
    for (int i = 0; i < playlist->num_tracks; i++) {
        printf("%d. %s by %s from the album %s (%d)\n", i+1, playlist->tracks[i].title, playlist->tracks[i].artist, playlist->tracks[i].album, playlist->tracks[i].year);
    }
}

// Function to search a track by title
struct track *search_track_by_title(struct track_list *playlist, char *title) {
    for (int i = 0; i < playlist->num_tracks; i++) {
        if (strcmp(playlist->tracks[i].title, title) == 0) {
            return &playlist->tracks[i];
        }
    }
    return NULL;
}

// Function to search a track by artist
struct track *search_track_by_artist(struct track_list *playlist, char *artist) {
    for (int i = 0; i < playlist->num_tracks; i++) {
        if (strcmp(playlist->tracks[i].artist, artist) == 0) {
            return &playlist->tracks[i];
        }
    }
    return NULL;
}

// Function to search a track by album
struct track *search_track_by_album(struct track_list *playlist, char *album) {
    for (int i = 0; i < playlist->num_tracks; i++) {
        if (strcmp(playlist->tracks[i].album, album) == 0) {
            return &playlist->tracks[i];
        }
    }
    return NULL;
}

// Function to search a track by year
struct track *search_track_by_year(struct track_list *playlist, int year) {
    for (int i = 0; i < playlist->num_tracks; i++) {
        if (playlist->tracks[i].year == year) {
            return &playlist->tracks[i];
        }
    }
    return NULL;
}

// Function to delete a track from the playlist
void delete_track(struct track_list *playlist, int index) {
    for (int i = index; i < playlist->num_tracks - 1; i++) {
        playlist->tracks[i] = playlist->tracks[i+1];
    }
    playlist->num_tracks--;
}

// Main function
int main() {
    // Create a playlist
    struct track_list playlist;
    playlist.num_tracks = 0;

    // Add some tracks to the playlist
    struct track track1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975};
    add_track(&playlist, track1);

    struct track track2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971};
    add_track(&playlist, track2);

    struct track track3 = {"Hotel California", "Eagles", "Hotel California", 1976};
    add_track(&playlist, track3);

    // Display the playlist
    printf("Your playlist:\n");
    display_playlist(&playlist);

    // Search for a track by title
    char *title = "Stairway to Heaven";
    struct track *track = search_track_by_title(&playlist, title);
    if (track != NULL) {
        printf("Found track: %s by %s from the album %s (%d)\n", track->title, track->artist, track->album, track->year);
    } else {
        printf("Track not found.\n");
    }

    // Delete the track from the playlist
    int index = 1;
    delete_track(&playlist, index);

    // Display the playlist again
    printf("Your playlist after deleting the track:\n");
    display_playlist(&playlist);

    return 0;
}