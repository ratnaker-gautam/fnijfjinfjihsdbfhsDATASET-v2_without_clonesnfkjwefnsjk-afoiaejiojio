//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the library structure
typedef struct {
    char title[50];
    char artist[50];
    char album[50];
    int year;
    int track_number;
} song;

// Function to create a new library
void create_library(song **library, int *library_size) {
    *library = malloc(sizeof(song) * *library_size);
    
    // Initialize library size to zero
    *library_size = 0;
    
    // Ask the user to enter the number of songs in the library
    printf("How many songs do you want to add to the library? ");
    
    scanf("%d", library_size);
}

// Function to add a song to the library
song add_song(song *library, int library_size) {
    song new_song;

    // Get the song title
    printf("Enter the song title: ");
    scanf(" %[^\n]%*c", new_song.title);

    // Get the song artist
    printf("Enter the song artist: ");
    scanf(" %[^\n]%*c", new_song.artist);

    // Get the song album
    printf("Enter the song album: ");
    scanf(" %[^\n]%*c", new_song.album);

    // Get the song year
    printf("Enter the song year: ");
    scanf("%d", &new_song.year);

    // Get the song track number
    printf("Enter the song track number: ");
    scanf("%d", &new_song.track_number);
    
    return new_song;
}

// Function to print the library
void print_library(song *library, int library_size) {
    printf("\n");
   // Loop through the library and print each song
    for (int i = 0; i < library_size; i++) {
        printf("Title: %s\n", library[i].title);
        printf("Artist: %s\n", library[i].artist);
        printf("Album: %s\n", library[i].album);
        printf("Year: %d\n", library[i].year);
        printf("Track number: %d\n", library[i].track_number);
        printf("\n");
    }
 }
 
// Function to sort the library by title
song *sort_library_by_title(song *library, int library_size){
    song temp;
    
    // Loop through the library and compare each song to the next song
    for (int i = 0; i < library_size - 1; i++) {
        for (int j = i + 1; j < library_size; j++) {
            // If the current song is greater than the next song, swap the two songs
            if (strcmp(library[i].title, library[j].title) > 0) {
                temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
    return library;
}

//Function to search the library for a given song title
song *search_library_by_title(song *library, int library_size, char *title) {
    // Loop through the library and compare each song to the given title
    for (int i = 0; i < library_size; i++) {
        if (strcmp(library[i].title, title) == 0) {
            return &library[i];
        }
    }
    
    // If the song is not found, return NULL
    return NULL;
}

// Function to delete a song from the Library
song *delete_song_from_library(song *library, int *library_size, char *title) {
    // Find the song in the library
    song *song_to_delete = search_library_by_title(library, *library_size, title);
    
    // If the song is not found, return NULL
    if (song_to_delete == NULL) {
        return NULL;
    }
    
    // Shift all the songs after the song to delete to the left
    for (int i = song_to_delete - library; i < *library_size - 1; i++) {
        library[i] = library[i + 1];
    }
    
    // Decrement the library size
    (*library_size)--;
    
    // Reallocate the library to the new size
    library = realloc(library, sizeof(song) * *library_size);
    
    // Return the deleted song
    return song_to_delete;
}
// Function to get user input
char *get_user_input(char *prompt) {
    char *input = malloc(100);
    
    printf("%s", prompt);
    scanf(" %[^\n]%*c", input);
    
    return input;
}

int main() {
    // Declare the library and library size
    song *library;
    int library_size;
    int choice, list_choice;
    
    // Create the library
    create_library(&library, &library_size);
    
    // Add songs to the library
    for (int i = 0; i < library_size; i++) {
        library[i] = add_song(library, library_size);
    }
    
    
    // Print the library
    printf("\nThe current library:\n");
    print_library(library, library_size);
    
    
    while(choice != 4){
        printf("1. Add song\n2. Sort Library\n3. Search for a song\n4. Delete a song\n5. Exit\nEnter a choice: ");
        scanf("%d", &choice);
    
    switch(choice) {
        case 1:
            // Add a song
            library[library_size] = add_song(library, library_size);
            library_size++;
            library = realloc(library, sizeof(song) * library_size);
            break;
        case 2:
            // Sort the library
            library = sort_library_by_title(library, library_size);
            printf("\nThe sorted library:\n");
            print_library(library, library_size);
            break;
        case 3:
            // Search for a song
            char *title = get_user_input("Enter the title of the song you want to search for: ");
            song *song_found = search_library_by_title(library, library_size, title);
            if (song_found == NULL) {
                printf("Song not found!\n");
            } else {
                printf("Song found!\n");
                printf("Title: %s\n", song_found->title);
                printf("Artist: %s\n", song_found->artist);
                printf("Album: %s\n", song_found->album);
                printf("Year: %d\n", song_found->year);
                printf("Track number: %d\n", song_found->track_number);
            }
            free(title);
            break;
        case 4:
            // Delete a song
            char *title_to_delete = get_user_input("Enter the title of the song you want to delete: ");
            song *song_to_delete = delete_song_from_library(library, &library_size, title_to_delete);
            if (song_to_delete == NULL) {
                printf("Song not found!\n");
            } else {
                printf("Song deleted!\n");
            }
            free(title_to_delete);
            break;
        case 5:
            printf("Goodbye.\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
            break;
        }
    }
    
    return 0;
}