//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSICS 100
#define MAX_LENGTH 100

typedef struct {
    char title[MAX_LENGTH];
    char artist[MAX_LENGTH];
    char genre[MAX_LENGTH];
    int year;
} Music;

typedef struct {
    Music library[MAX_MUSICS];
    int count;
} MusicLibrary;

void initializeLibrary(MusicLibrary *lib) {
    lib->count = 0;
}

void addMusic(MusicLibrary *lib) {
    if (lib->count >= MAX_MUSICS) {
        printf("Library is full! Cannot add more music.\n");
        return;
    }
    Music newMusic;
    printf("Enter music title: ");
    getchar(); // clear newline
    fgets(newMusic.title, MAX_LENGTH, stdin);
    newMusic.title[strcspn(newMusic.title, "\n")] = 0; // Remove newline

    printf("Enter artist: ");
    fgets(newMusic.artist, MAX_LENGTH, stdin);
    newMusic.artist[strcspn(newMusic.artist, "\n")] = 0; // Remove newline

    printf("Enter genre: ");
    fgets(newMusic.genre, MAX_LENGTH, stdin);
    newMusic.genre[strcspn(newMusic.genre, "\n")] = 0; // Remove newline

    printf("Enter release year: ");
    scanf("%d", &newMusic.year);

    lib->library[lib->count] = newMusic;
    lib->count++;

    printf("Music added successfully!\n");
}

void displayMusic(const MusicLibrary *lib) {
    if (lib->count == 0) {
        printf("No music in the library.\n");
        return;
    }
    printf("\nMusic Library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("Title: %s\n", lib->library[i].title);
        printf("Artist: %s\n", lib->library[i].artist);
        printf("Genre: %s\n", lib->library[i].genre);
        printf("Year: %d\n\n", lib->library[i].year);
    }
}

void searchMusic(const MusicLibrary *lib) {
    char searchTitle[MAX_LENGTH];
    printf("Enter the title of the music to search: ");
    getchar(); // clear newline
    fgets(searchTitle, MAX_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < lib->count; i++) {
        if (strcasecmp(lib->library[i].title, searchTitle) == 0) {
            printf("Music found:\n");
            printf("Title: %s\n", lib->library[i].title);
            printf("Artist: %s\n", lib->library[i].artist);
            printf("Genre: %s\n", lib->library[i].genre);
            printf("Year: %d\n\n", lib->library[i].year);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Music not found in the library.\n");
    }
}

void deleteMusic(MusicLibrary *lib) {
    char deleteTitle[MAX_LENGTH];
    printf("Enter the title of the music to delete: ");
    getchar(); // clear newline
    fgets(deleteTitle, MAX_LENGTH, stdin);
    deleteTitle[strcspn(deleteTitle, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < lib->count; i++) {
        if (strcasecmp(lib->library[i].title, deleteTitle) == 0) {
            found = 1;
            for (int j = i; j < lib->count - 1; j++) {
                lib->library[j] = lib->library[j + 1]; // Shift elements
            }
            lib->count--;
            printf("Music deleted successfully!\n");
            break;
        }
    }
    if (!found) {
        printf("Music not found in the library.\n");
    }
}

void saveLibrary(const MusicLibrary *lib) {
    FILE *file = fopen("music_library.txt", "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < lib->count; i++) {
        fprintf(file, "%s,%s,%s,%d\n", lib->library[i].title, lib->library[i].artist, lib->library[i].genre, lib->library[i].year);
    }
    fclose(file);
    printf("Library saved successfully!\n");
}

void loadLibrary(MusicLibrary *lib) {
    FILE *file = fopen("music_library.txt", "r");
    if (!file) {
        printf("No previous library found.\n");
        return;
    }
    while (fscanf(file, "%99[^,],%99[^,],%99[^,],%d\n", lib->library[lib->count].title, lib->library[lib->count].artist, lib->library[lib->count].genre, &lib->library[lib->count].year) == 4) {
        lib->count++;
    }
    fclose(file);
    printf("Library loaded successfully!\n");
}

void showMenu() {
    printf("\n=========================\n");
    printf(" Music Library Management\n");
    printf("=========================\n");
    printf("1. Add Music\n");
    printf("2. Display Music\n");
    printf("3. Search Music\n");
    printf("4. Delete Music\n");
    printf("5. Save Library\n");
    printf("6. Load Library\n");
    printf("7. Exit\n");
    printf("=========================\n");
}

int main() {
    MusicLibrary library;
    initializeLibrary(&library);
    loadLibrary(&library);

    int choice;
    do {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMusic(&library);
                break;
            case 2:
                displayMusic(&library);
                break;
            case 3:
                searchMusic(&library);
                break;
            case 4:
                deleteMusic(&library);
                break;
            case 5:
                saveLibrary(&library);
                break;
            case 6:
                loadLibrary(&library);
                break;
            case 7:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 7);

    return 0;
}