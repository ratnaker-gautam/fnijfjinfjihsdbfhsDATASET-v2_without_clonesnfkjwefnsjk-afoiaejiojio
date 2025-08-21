//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SONGS 100

typedef struct song {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track;
} song_t;

// Function to create a new song
song_t *create_song(char *title, char *artist, char *album, int year, int track) {
    song_t *song = malloc(sizeof(song_t));
    strcpy(song->title, title);
    strcpy(song->artist, artist);
    strcpy(song->album, album);
    song->year = year;
    song->track = track;
    return song;
}

// Function to print a song
void print_song(song_t *song) {
    printf("Title: %s\n", song->title);
    printf("Artist: %s\n", song->artist);
    printf("Album: %s\n", song->album);
    printf("Year: %d\n", song->year);
    printf("Track: %d\n", song->track);
    printf("\n");
}

// Function to compare two songs by title
int compare_songs_by_title(const void *a, const void *b) {
    song_t *song1 = (song_t *)a;
    song_t *song2 = (song_t *)b;
    return strcmp(song1->title, song2->title);
}

// Function to compare two songs by artist
int compare_songs_by_artist(const void *a, const void *b) {
    song_t *song1 = (song_t *)a;
    song_t *song2 = (song_t *)b;
    return strcmp(song1->artist, song2->artist);
}

// Function to compare two songs by album
int compare_songs_by_album(const void *a, const void *b) {
    song_t *song1 = (song_t *)a;
    song_t *song2 = (song_t *)b;
    return strcmp(song1->album, song2->album);
}

// Function to compare two songs by year
int compare_songs_by_year(const void *a, const void *b) {
    song_t *song1 = (song_t *)a;
    song_t *song2 = (song_t *)b;
    return song1->year - song2->year;
}

// Function to compare two songs by track
int compare_songs_by_track(const void *a, const void *b) {
    song_t *song1 = (song_t *)a;
    song_t *song2 = (song_t *)b;
    return song1->track - song2->track;
}

// Function to sort songs by a given criteria
void sort_songs(song_t **songs, int num_songs, int criteria) {
    switch (criteria) {
        case 1:
            qsort(songs, num_songs, sizeof(song_t), compare_songs_by_title);
            break;
        case 2:
            qsort(songs, num_songs, sizeof(song_t), compare_songs_by_artist);
            break;
        case 3:
            qsort(songs, num_songs, sizeof(song_t), compare_songs_by_album);
            break;
        case 4:
            qsort(songs, num_songs, sizeof(song_t), compare_songs_by_year);
            break;
        case 5:
            qsort(songs, num_songs, sizeof(song_t), compare_songs_by_track);
            break;
        default:
            break;
    }
}

// Function to print a menu of options
void print_menu() {
    printf("\n");
    printf("1. Add a new song\n");
    printf("2. Print all songs\n");
    printf("3. Sort songs by title\n");
    printf("4. Sort songs by artist\n");
    printf("5. Sort songs by album\n");
    printf("6. Sort songs by year\n");
    printf("7. Sort songs by track\n");
    printf("8. Exit\n");
    printf("\n");
}

// Function to get user input
int get_user_input() {
    int input;
    printf("Enter your choice: ");
    scanf("%d", &input);
    return input;
}

// Main function
int main() {
    // Create an array of songs
    song_t *songs[MAX_SONGS];
    int num_songs = 0;

    // Add some songs to the array
    songs[num_songs++] = create_song("Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975, 1);
    songs[num_songs++] = create_song("Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971, 1);
    songs[num_songs++] = create_song("Hotel California", "Eagles", "Hotel California", 1976, 1);
    songs[num_songs++] = create_song("Imagine", "John Lennon", "Imagine", 1971, 1);
    songs[num_songs++] = create_song("Yesterday", "The Beatles", "Help!", 1965, 1);

    // Print the initial menu
    print_menu();

    // Get user input
    int input = get_user_input();

    // Loop until the user exits
    while (input != 8) {
        switch (input) {
            case 1:
                // Add a new song
                char title[50];
                char artist[50];
                char album[50];
                int year;
                int track;
                printf("Enter the title of the song: ");
                scanf("%s", title);
                printf("Enter the artist of the song: ");
                scanf("%s", artist);
                printf("Enter the album of the song: ");
                scanf("%s", album);
                printf("Enter the year the song was released: ");
                scanf("%d", &year);
                printf("Enter the track number of the song: ");
                scanf("%d", &track);
                songs[num_songs++] = create_song(title, artist, album, year, track);
                break;
            case 2:
                // Print all songs
                for (int i = 0; i < num_songs; i++) {
                    print_song(songs[i]);
                }
                break;
            case 3:
                // Sort songs by title
                sort_songs(songs, num_songs, 1);
                break;
            case 4:
                // Sort songs by artist
                sort_songs(songs, num_songs, 2);
                break;
            case 5:
                // Sort songs by album
                sort_songs(songs, num_songs, 3);
                break;
            case 6:
                // Sort songs by year
                sort_songs(songs, num_songs, 4);
                break;
            case 7:
                // Sort songs by track
                sort_songs(songs, num_songs, 5);
                break;
            default:
                break;
        }

        // Print the menu again
        print_menu();

        // Get user input
        input = get_user_input();
    }

    // Free the memory allocated for the songs
    for (int i = 0; i < num_songs; i++) {
        free(songs[i]);
    }

    return 0;
}