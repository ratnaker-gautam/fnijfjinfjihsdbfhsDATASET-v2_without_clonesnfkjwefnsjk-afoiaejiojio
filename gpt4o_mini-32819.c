//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSICS 100
#define TITLE_LEN 100
#define ARTIST_LEN 100
#define ALBUM_LEN 100

typedef struct {
    char title[TITLE_LEN];
    char artist[ARTIST_LEN];
    char album[ALBUM_LEN];
    int year;
} Music;

void addMusic(Music *library, int *count);
void displayMusic(const Music *library, int count);
void searchMusic(const Music *library, int count);
void deleteMusic(Music *library, int *count);
void saveLibraryToFile(const Music *library, int count);
void loadLibraryFromFile(Music *library, int *count);
void initializeLibrary(Music *library, int *count);

int main() {
    Music library[MAX_MUSICS];
    int count = 0;
    int choice;

    loadLibraryFromFile(library, &count);

    do {
        printf("\n--- Music Library Management System ---\n");
        printf("1. Add Music\n");
        printf("2. Display Music\n");
        printf("3. Search Music\n");
        printf("4. Delete Music\n");
        printf("5. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // clear newline

        switch (choice) {
            case 1:
                addMusic(library, &count);
                break;
            case 2:
                displayMusic(library, count);
                break;
            case 3:
                searchMusic(library, count);
                break;
            case 4:
                deleteMusic(library, &count);
                break;
            case 5:
                saveLibraryToFile(library, count);
                printf("Library saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void addMusic(Music *library, int *count) {
    if (*count >= MAX_MUSICS) {
        printf("Music library is full!\n");
        return;
    }
    printf("Enter title: ");
    fgets(library[*count].title, TITLE_LEN, stdin);
    library[*count].title[strcspn(library[*count].title, "\n")] = 0; // remove newline

    printf("Enter artist: ");
    fgets(library[*count].artist, ARTIST_LEN, stdin);
    library[*count].artist[strcspn(library[*count].artist, "\n")] = 0; // remove newline

    printf("Enter album: ");
    fgets(library[*count].album, ALBUM_LEN, stdin);
    library[*count].album[strcspn(library[*count].album, "\n")] = 0; // remove newline

    printf("Enter year: ");
    scanf("%d", &library[*count].year);
    getchar();  // clear newline

    (*count)++;
    printf("Music added successfully!\n");
}

void displayMusic(const Music *library, int count) {
    if (count == 0) {
        printf("No music found in the library.\n");
        return;
    }
    printf("\n--- Music Library ---\n");
    for (int i = 0; i < count; i++) {
        printf("Title: %s, Artist: %s, Album: %s, Year: %d\n",
                library[i].title, library[i].artist,
                library[i].album, library[i].year);
    }
}

void searchMusic(const Music *library, int count) {
    char searchTitle[TITLE_LEN];
    printf("Enter title to search: ");
    fgets(searchTitle, TITLE_LEN, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // remove newline

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(library[i].title, searchTitle) == 0) {
            printf("Found: Title: %s, Artist: %s, Album: %s, Year: %d\n",
                    library[i].title, library[i].artist,
                    library[i].album, library[i].year);
            found = 1;
        }
    }
    if (!found) {
        printf("No music found with title: %s\n", searchTitle);
    }
}

void deleteMusic(Music *library, int *count) {
    char deleteTitle[TITLE_LEN];
    printf("Enter title of music to delete: ");
    fgets(deleteTitle, TITLE_LEN, stdin);
    deleteTitle[strcspn(deleteTitle, "\n")] = 0; // remove newline

    int found = -1;
    for (int i = 0; i < *count; i++) {
        if (strcasecmp(library[i].title, deleteTitle) == 0) {
            found = i;
            break;
        }
    }

    if (found >= 0) {
        for (int i = found; i < *count - 1; i++) {
            library[i] = library[i + 1];
        }
        (*count)--;
        printf("Music deleted successfully!\n");
    } else {
        printf("No music found with title: %s\n", deleteTitle);
    }
}

void saveLibraryToFile(const Music *library, int count) {
    FILE *file = fopen("music_library.txt", "w");
    if (file == NULL) {
        printf("Error: Could not save library to file.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%s|%s|%d\n",
                library[i].title, library[i].artist,
                library[i].album, library[i].year);
    }
    fclose(file);
    printf("Library saved to music_library.txt\n");
}

void loadLibraryFromFile(Music *library, int *count) {
    FILE *file = fopen("music_library.txt", "r");
    if (file == NULL) {
        printf("No saved library found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%99[^|]|%99[^|]|%99[^|]|%d\n", 
                  library[*count].title, library[*count].artist, 
                  library[*count].album, &library[*count].year) == 4) {
        (*count)++;
    }
    fclose(file);
    printf("Library loaded successfully with %d music entries.\n", *count);
}

void initializeLibrary(Music *library, int *count) {
    *count = 0;
}