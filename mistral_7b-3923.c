//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>

#define MAX_PATH 1024
#define CLUE_COUNT 5

typedef struct Clue {
    char* path;
    char* hint;
} Clue;

Clue clues[CLUE_COUNT] = {
    {"./documents/contracts", "Where contracts are kept safe and sound."},
    {"../data/media", "A place for all your favorite media files."},
    {"../../public/html", "Home of all the public webpages."},
    {"./Downloads/PDFs", "A folder full of informative PDF files."},
    {"../Users/Desktop", "The place where happy users keep their shortcuts."}
};

int main(int argc, char** argv) {
    int current_clue = 0;
    char current_path[MAX_PATH];
    DIR* dir;
    struct dirent* entry;
    int file_found = 0;

    printf("Hello, Happy File Hunter!\n");
    printf("You have been tasked with finding the elusive 'smile.txt' file.\n");
    printf("To help you on your quest, I will provide you with clues.\n");

    while (!file_found && current_clue < CLUE_COUNT) {
        printf("\nClue %d:\n%s\n", current_clue + 1, clues[current_clue].hint);

        strcpy(current_path, "");
        strcat(current_path, clues[current_clue].path);

        if (chdir(current_path) != 0) {
            perror("Error changing directory");
            current_clue++;
            continue;
        }

        dir = opendir(".");

        if (dir == NULL) {
            perror("Error opening directory");
            current_clue++;
            continue;
        }

        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, "smile.txt") == 0) {
                printf("\nCongratulations, you have found the 'smile.txt' file!\n");
                file_found = 1;
                break;
            }
        }

        closedir(dir);
        chdir(".."); // Back to the previous directory
        current_clue++;
    }

    if (!file_found) {
        printf("\nI'm sorry, you did not find the 'smile.txt' file within the given clues.\n");
    }

    return 0;
}