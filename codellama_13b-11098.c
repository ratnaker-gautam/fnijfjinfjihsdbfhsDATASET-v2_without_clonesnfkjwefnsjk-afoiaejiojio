//Code Llama-13B DATASET v1.0 Category: Music Library Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store song details
struct Song {
    char title[100];
    char artist[100];
    char genre[50];
    int play_count;
};

// Function to add a song to the library
void addSong(struct Song library[], int *num_songs) {
    // Get song details from user
    printf("Enter song title: ");
    scanf("%99s", library[*num_songs].title);
    printf("Enter artist: ");
    scanf("%99s", library[*num_songs].artist);
    printf("Enter genre: ");
    scanf("%49s", library[*num_songs].genre);
    // Increment number of songs in library
    (*num_songs)++;
}

// Function to display all songs in the library
void displayLibrary(struct Song library[], int num_songs) {
    printf("Song Library:\n");
    for (int i = 0; i < num_songs; i++) {
        printf("%d. %s by %s (%s)\n", i + 1, library[i].title, library[i].artist, library[i].genre);
    }
}

// Function to play a song
void playSong(struct Song library[], int num_songs, int song_number) {
    // Check if song number is valid
    if (song_number < 1 || song_number > num_songs) {
        printf("Invalid song number.\n");
        return;
    }
    // Increment play count for selected song
    library[song_number - 1].play_count++;
    // Display song details
    printf("Playing %s by %s (%s)...\n", library[song_number - 1].title, library[song_number - 1].artist, library[song_number - 1].genre);
}

// Function to display top songs
void displayTopSongs(struct Song library[], int num_songs) {
    // Create an array to store top songs
    struct Song top_songs[10];
    // Initialize top songs array
    for (int i = 0; i < 10; i++) {
        top_songs[i].title[0] = '\0';
        top_songs[i].artist[0] = '\0';
        top_songs[i].genre[0] = '\0';
        top_songs[i].play_count = 0;
    }
    // Iterate through library and find top 10 songs
    for (int i = 0; i < num_songs; i++) {
        // Check if song play count is greater than any top song
        int top_song_index = -1;
        for (int j = 0; j < 10; j++) {
            if (library[i].play_count > top_songs[j].play_count) {
                top_song_index = j;
                break;
            }
        }
        // If top song found, add it to top songs array
        if (top_song_index != -1) {
            strcpy(top_songs[top_song_index].title, library[i].title);
            strcpy(top_songs[top_song_index].artist, library[i].artist);
            strcpy(top_songs[top_song_index].genre, library[i].genre);
            top_songs[top_song_index].play_count = library[i].play_count;
        }
    }
    // Display top songs
    printf("Top 10 Songs:\n");
    for (int i = 0; i < 10; i++) {
        if (top_songs[i].title[0] != '\0') {
            printf("%d. %s by %s (%s) - %d plays\n", i + 1, top_songs[i].title, top_songs[i].artist, top_songs[i].genre, top_songs[i].play_count);
        }
    }
}

int main() {
    // Initialize library array
    struct Song library[100];
    int num_songs = 0;
    // Add songs to library
    addSong(library, &num_songs);
    addSong(library, &num_songs);
    addSong(library, &num_songs);
    // Display all songs in the library
    displayLibrary(library, num_songs);
    // Play a song
    playSong(library, num_songs, 1);
    // Display top songs
    displayTopSongs(library, num_songs);
    return 0;
}