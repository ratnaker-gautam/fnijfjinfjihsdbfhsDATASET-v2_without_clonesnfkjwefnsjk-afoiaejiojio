//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_URLS 100
#define MAX_URL_LENGTH 256
#define MAX_NAME_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char url[MAX_URL_LENGTH];
} Bookmark;

typedef struct {
    Bookmark bookmarks[MAX_URLS];
    int count;
} BookmarkManager;

void addBookmark(BookmarkManager* bm, const char* name, const char* url) {
    if (bm->count < MAX_URLS) {
        strncpy(bm->bookmarks[bm->count].name, name, MAX_NAME_LENGTH);
        strncpy(bm->bookmarks[bm->count].url, url, MAX_URL_LENGTH);
        bm->count++;
        printf("Bookmark added: %s - %s\n", name, url);
    } else {
        printf("Error: Bookmark limit reached.\n");
    }
}

void displayBookmarks(const BookmarkManager* bm) {
    if (bm->count == 0) {
        printf("No bookmarks available.\n");
        return;
    }
    printf("Bookmarks:\n");
    for (int i = 0; i < bm->count; ++i) {
        printf("%d: %s - %s\n", i + 1, bm->bookmarks[i].name, bm->bookmarks[i].url);
    }
}

void saveBookmarksToFile(const BookmarkManager* bm, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < bm->count; ++i) {
        fprintf(file, "%s:%s\n", bm->bookmarks[i].name, bm->bookmarks[i].url);
    }
    fclose(file);
    printf("Bookmarks saved to file: %s\n", filename);
}

void loadBookmarksFromFile(BookmarkManager* bm, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file for reading.\n");
        return;
    }
    char line[512];
    while (fgets(line, sizeof(line), file) && bm->count < MAX_URLS) {
        char* name = strtok(line, ":");
        char* url = strtok(NULL, "\n");
        if (name && url) {
            addBookmark(bm, name, url);
        }
    }
    fclose(file);
    printf("Bookmarks loaded from file: %s\n", filename);
}

void clearBookmarks(BookmarkManager* bm) {
    bm->count = 0;
    printf("All bookmarks cleared.\n");
}

void showHelp() {
    printf("Post-Apocalyptic Bookmark Manager\n");
    printf("Commands:\n");
    printf("add <name> <url> - Add a new bookmark\n");
    printf("list - List all bookmarks\n");
    printf("save <filename> - Save bookmarks to a file\n");
    printf("load <filename> - Load bookmarks from a file\n");
    printf("clear - Clear all bookmarks\n");
    printf("help - Show this help message\n");
    printf("exit - Exit the program\n");
}

int main() {
    BookmarkManager bookmarkManager = {0};
    char command[512];

    printf("You stand in the ruins of the old world, a forgotten browser plugin on the remnants of your device.\n");
    printf("Reclaim your memory: Use 'help' to see available commands.\n");

    while (1) {
        printf(">> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        char* token = strtok(command, " \n");
        if (!token) continue;

        if (strcmp(token, "add") == 0) {
            char* name = strtok(NULL, " \n");
            char* url = strtok(NULL, " \n");
            if (name && url) {
                addBookmark(&bookmarkManager, name, url);
            } else {
                printf("Error: Invalid arguments for add command.\n");
            }
        } else if (strcmp(token, "list") == 0) {
            displayBookmarks(&bookmarkManager);
        } else if (strcmp(token, "save") == 0) {
            char* filename = strtok(NULL, " \n");
            if (filename) {
                saveBookmarksToFile(&bookmarkManager, filename);
            } else {
                printf("Error: Filename is required for save command.\n");
            }
        } else if (strcmp(token, "load") == 0) {
            char* filename = strtok(NULL, " \n");
            if (filename) {
                loadBookmarksFromFile(&bookmarkManager, filename);
            } else {
                printf("Error: Filename is required for load command.\n");
            }
        } else if (strcmp(token, "clear") == 0) {
            clearBookmarks(&bookmarkManager);
        } else if (strcmp(token, "help") == 0) {
            showHelp();
        } else if (strcmp(token, "exit") == 0) {
            printf("Goodbye, seeker of knowledge.\n");
            break;
        } else {
            printf("Error: Unknown command '%s'.\n", token);
        }
    }
    
    return 0;
}