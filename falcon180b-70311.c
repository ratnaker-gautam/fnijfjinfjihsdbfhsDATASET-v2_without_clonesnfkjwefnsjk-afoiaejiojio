//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MUSIC_FILES 100
#define MAX_FILE_NAME 100
#define MAX_ARTIST_NAME 50
#define MAX_ALBUM_NAME 50
#define MAX_GENRE_NAME 50
#define MAX_YEAR 4

typedef struct {
    char file_name[MAX_FILE_NAME];
    char artist_name[MAX_ARTIST_NAME];
    char album_name[MAX_ALBUM_NAME];
    char genre_name[MAX_GENRE_NAME];
    char year[MAX_YEAR];
} music_file;

int main() {
    int num_music_files = 0;
    music_file music_library[MAX_MUSIC_FILES];

    // Initialize music library
    for (int i = 0; i < MAX_MUSIC_FILES; i++) {
        strcpy(music_library[i].file_name, "");
        strcpy(music_library[i].artist_name, "");
        strcpy(music_library[i].album_name, "");
        strcpy(music_library[i].genre_name, "");
        strcpy(music_library[i].year, "");
    }

    // Load music files from disk
    FILE *file = fopen("music_library.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open music library file.\n");
        return 1;
    }

    char line[MAX_FILE_NAME];
    while (fgets(line, MAX_FILE_NAME, file)!= NULL) {
        int file_name_len = strlen(line);
        if (line[file_name_len - 1] == '\n') {
            line[file_name_len - 1] = '\0';
        }
        strcpy(music_library[num_music_files].file_name, line);
        strcpy(music_library[num_music_files].artist_name, "");
        strcpy(music_library[num_music_files].album_name, "");
        strcpy(music_library[num_music_files].genre_name, "");
        strcpy(music_library[num_music_files].year, "");
        num_music_files++;
    }
    fclose(file);

    // Search for music files
    char search_query[MAX_FILE_NAME];
    printf("Enter search query: ");
    scanf("%s", search_query);

    int search_results = 0;
    for (int i = 0; i < num_music_files; i++) {
        if (strstr(music_library[i].file_name, search_query)!= NULL) {
            printf("File name: %s\n", music_library[i].file_name);
            printf("Artist name: ");
            for (int j = 0; j < strlen(music_library[i].artist_name); j++) {
                if (isalpha(music_library[i].artist_name[j])) {
                    printf("%c", toupper(music_library[i].artist_name[j]));
                }
            }
            printf("\nAlbum name: %s\n", music_library[i].album_name);
            printf("Genre name: %s\n", music_library[i].genre_name);
            printf("Year: %s\n\n", music_library[i].year);
            search_results++;
        }
    }

    if (search_results == 0) {
        printf("No results found.\n");
    }

    return 0;
}