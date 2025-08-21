//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC 100
#define TITLE_LENGTH 100
#define ARTIST_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
} Music;

typedef struct {
    Music library[MAX_MUSIC];
    int count;
} MusicLibrary;

// Function declarations
void addMusic(MusicLibrary* lib);
void displayLibrary(const MusicLibrary* lib);
void searchMusic(const MusicLibrary* lib);
void deleteMusic(MusicLibrary* lib);
void menu();

int main() {
    MusicLibrary library = {0};
    int choice;

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addMusic(&library);
                break;
            case 2:
                displayLibrary(&library);
                break;
            case 3:
                searchMusic(&library);
                break;
            case 4:
                deleteMusic(&library);
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void menu() {
    printf("\n--- Music Library Management System ---\n");
    printf("1. Add Music\n");
    printf("2. Display Library\n");
    printf("3. Search Music\n");
    printf("4. Delete Music\n");
    printf("5. Exit\n");
}

void addMusic(MusicLibrary* lib) {
    if (lib->count >= MAX_MUSIC) {
        printf("Library is full! Cannot add more music.\n");
        return;
    }
    printf("Enter music title: ");
    getchar();  // To consume the newline character from previous input
    fgets(lib->library[lib->count].title, TITLE_LENGTH, stdin);
    lib->library[lib->count].title[strcspn(lib->library[lib->count].title, "\n")] = 0;  // Remove newline
    printf("Enter artist name: ");
    fgets(lib->library[lib->count].artist, ARTIST_LENGTH, stdin);
    lib->library[lib->count].artist[strcspn(lib->library[lib->count].artist, "\n")] = 0;  // Remove newline
    lib->count++;
    printf("Music added successfully!\n");
}

void displayLibrary(const MusicLibrary* lib) {
    if (lib->count == 0) {
        printf("Library is empty!\n");
        return;
    }
    printf("\n--- Music Library ---\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d. Title: %s | Artist: %s\n", i + 1, lib->library[i].title, lib->library[i].artist);
    }
}

void searchMusic(const MusicLibrary* lib) {
    if (lib->count == 0) {
        printf("Library is empty!\n");
        return;
    }
    char searchTitle[TITLE_LENGTH];
    printf("Enter music title to search: ");
    getchar();  // To consume the newline character
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0;  // Remove newline

    int found = 0;
    for (int i = 0; i < lib->count; i++) {
        if (strcasecmp(lib->library[i].title, searchTitle) == 0) {
            printf("Found: Title: %s | Artist: %s\n", lib->library[i].title, lib->library[i].artist);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Music not found in the library.\n");
    }
}

void deleteMusic(MusicLibrary* lib) {
    if (lib->count == 0) {
        printf("Library is empty!\n");
        return;
    }
    int index;
    printf("Enter the number of the music to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > lib->count) {
        printf("Invalid selection.\n");
        return;
    }
    
    for (int i = index - 1; i < lib->count - 1; i++) {
        lib->library[i] = lib->library[i + 1];
    }
    lib->count--;
    printf("Music deleted successfully!\n");
}