//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MUSIC 100
#define TITLE_LENGTH 50
#define ARTIST_LENGTH 50

struct Music {
    char title[TITLE_LENGTH];
    char artist[ARTIST_LENGTH];
    int year;
};

struct MusicLibrary {
    struct Music collection[MAX_MUSIC];
    int count;
};

void initializeLibrary(struct MusicLibrary* library) {
    library->count = 0;
}

void addMusic(struct MusicLibrary* library) {
    if (library->count == MAX_MUSIC) {
        printf("The library is a garden, but too many flowers wilt!\n");
        return;
    }
    
    struct Music newMusic;
    printf("Dance with the echoes, enter music title: ");
    fgets(newMusic.title, TITLE_LENGTH, stdin);
    newMusic.title[strcspn(newMusic.title, "\n")] = 0; // Remove newline

    printf("Whisper the artist's name, as strokes of time flow: ");
    fgets(newMusic.artist, ARTIST_LENGTH, stdin);
    newMusic.artist[strcspn(newMusic.artist, "\n")] = 0; // Remove newline

    printf("Now paint the year it was born: ");
    scanf("%d", &newMusic.year);
    getchar(); // Consume newline left by scanf

    library->collection[library->count++] = newMusic;
    printf("The new music has joined the chorus of Kewl Kytar's Garden!\n");
}

void viewMusic(struct MusicLibrary* library) {
    if (library->count == 0) {
        printf("The music fades into silence...\n");
        return;
    }
    
    printf("The library sings its tunes:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Title: %s | Artist: %s | Year: %d\n",
            library->collection[i].title,
            library->collection[i].artist,
            library->collection[i].year);
    }
}

void removeMusic(struct MusicLibrary* library) {
    if (library->count == 0) {
        printf("To remove music when none is left, alas!\n");
        return;
    }

    char title[TITLE_LENGTH];
    printf("Which melody must dissolve into the ether? (enter title): ");
    fgets(title, TITLE_LENGTH, stdin);
    title[strcspn(title, "\n")] = 0; // Remove newline

    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->collection[i].title, title) == 0) {
            library->collection[i] = library->collection[library->count - 1]; // Move last music to the current index
            library->count--;
            printf("The melody has vanished, leaving only echoes behind!\n");
            return;
        }
    }

    printf("Alas! The title is a shadow in the valley of nothingness.\n");
}

void saveToFile(struct MusicLibrary* library) {
    FILE* file = fopen("music_library.txt", "w");
    if (file == NULL) {
        printf("The parchment, it crumbles... No writing shall be etched!\n");
        return;
    }

    for (int i = 0; i < library->count; i++) {
        fprintf(file, "%s,%s,%d\n",
            library->collection[i].title,
            library->collection[i].artist,
            library->collection[i].year);
    }

    fclose(file);
    printf("The tales of music have been sealed within the book of echoes!\n");
}

void loadFromFile(struct MusicLibrary* library) {
    FILE* file = fopen("music_library.txt", "r");
    if (file == NULL) {
        printf("The book of echoes remains unreadable... The void remains.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%49[^,],%d\n", library->collection[library->count].title,
                   library->collection[library->count].artist,
                   &library->collection[library->count].year) == 3) {
        library->count++;
        if (library->count == MAX_MUSIC) break;
    }

    fclose(file);
    printf("Whispers of past melodies have floated back into our realm!\n");
}

void printMenu() {
    printf("\nThe surrealist garden of music beckons:\n");
    printf("1. Add music\n");
    printf("2. View music\n");
    printf("3. Remove music\n");
    printf("4. Save to file\n");
    printf("5. Load from file\n");
    printf("6. Exit\n");
    printf("Choice: ");
}

int main() {
    struct MusicLibrary library;
    initializeLibrary(&library);
    
    loadFromFile(&library);

    int choice;
    while (1) {
        printMenu();
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                addMusic(&library);
                break;
            case 2:
                viewMusic(&library);
                break;
            case 3:
                removeMusic(&library);
                break;
            case 4:
                saveToFile(&library);
                break;
            case 5:
                loadFromFile(&library);
                break;
            case 6:
                printf("Fading into the ether... Goodbye, ephemeral music!\n");
                exit(0);
            default:
                printf("A misstep in this waltz, choose again!\n");
        }
    }
    return 0;
}