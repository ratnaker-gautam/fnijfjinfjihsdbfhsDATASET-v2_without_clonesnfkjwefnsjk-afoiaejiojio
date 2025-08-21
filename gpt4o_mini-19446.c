//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC 100

typedef struct {
    char title[100];
    char artist[100];
    int year;
} Music;

typedef struct {
    Music collection[MAX_MUSIC];
    int count;
} MusicLibrary;

void initializeLibrary(MusicLibrary* library) {
    library->count = 0;
}

void addMusic(MusicLibrary* library) {
    if (library->count >= MAX_MUSIC) {
        printf("Library is full, can't add more music.\n");
        return;
    }
    
    Music newMusic;
    printf("Enter the title of the music: ");
    getchar(); // Clean the buffer before reading string
    fgets(newMusic.title, sizeof(newMusic.title), stdin);
    newMusic.title[strcspn(newMusic.title, "\n")] = 0;  // remove newline
    printf("Enter the artist of the music: ");
    fgets(newMusic.artist, sizeof(newMusic.artist), stdin);
    newMusic.artist[strcspn(newMusic.artist, "\n")] = 0;  // remove newline
    printf("Enter the year of release: ");
    scanf("%d", &newMusic.year);
    
    library->collection[library->count++] = newMusic;
    printf("Music added successfully!\n");
}

void listMusic(const MusicLibrary* library) {
    if (library->count == 0) {
        printf("No music in the library.\n");
        return;
    }
    
    for (int i = 0; i < library->count; i++) {
        printf("%d. Title: %s | Artist: %s | Year: %d\n", i + 1, library->collection[i].title, library->collection[i].artist, library->collection[i].year);
    }
}

void searchMusic(const MusicLibrary* library) {
    char searchTitle[100];
    printf("Enter the title of the music to search: ");
    getchar(); // Clean the buffer before reading string
    fgets(searchTitle, sizeof(searchTitle), stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0;  // remove newline

    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->collection[i].title, searchTitle) != NULL) {
            printf("Found: %s by %s (%d)\n", library->collection[i].title, library->collection[i].artist, library->collection[i].year);
            found = 1;
        }
    }
    if (!found) {
        printf("No music found with the title '%s'.\n", searchTitle);
    }
}

void deleteMusic(MusicLibrary* library) {
    int index;
    printf("Enter the index of the music to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > library->count) {
        printf("Invalid index. No music deleted.\n");
        return;
    }
    
    for (int i = index - 1; i < library->count - 1; i++) {
        library->collection[i] = library->collection[i + 1];
    }
    library->count--;
    printf("Music deleted successfully!\n");
}

void saveLibraryToFile(const MusicLibrary* library, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    
    for (int i = 0; i < library->count; i++) {
        fprintf(file, "%s;%s;%d\n", library->collection[i].title, library->collection[i].artist, library->collection[i].year);
    }
    fclose(file);
    printf("Library saved to %s successfully!\n", filename);
}

void loadLibraryFromFile(MusicLibrary* library, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file for reading. Starting with an empty library.\n");
        return;
    }

    while (fscanf(file, " %99[^;]; %99[^;]; %d\n", library->collection[library->count].title,
           library->collection[library->count].artist,
           &library->collection[library->count].year) == 3) {
        library->count++;
        if (library->count >= MAX_MUSIC) {
            break;
        }
    }
    fclose(file);
    printf("Library loaded from %s successfully!\n", filename);
}

int main() {
    MusicLibrary library;
    initializeLibrary(&library);
    loadLibraryFromFile(&library, "music.txt");

    int choice;
    do {
        printf("\nMusic Library Management System\n");
        printf("1. Add Music\n");
        printf("2. List Music\n");
        printf("3. Search Music\n");
        printf("4. Delete Music\n");
        printf("5. Save Library to File\n");
        printf("6. Load Library from File\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMusic(&library); break;
            case 2: listMusic(&library); break;
            case 3: searchMusic(&library); break;
            case 4: deleteMusic(&library); break;
            case 5: saveLibraryToFile(&library, "music.txt"); break;
            case 6: loadLibraryFromFile(&library, "music.txt"); break;
            case 0: printf("Exiting the program...\n"); break;
            default: printf("Invalid option, please try again.\n");
        }
    } while (choice != 0);

    return 0;
}