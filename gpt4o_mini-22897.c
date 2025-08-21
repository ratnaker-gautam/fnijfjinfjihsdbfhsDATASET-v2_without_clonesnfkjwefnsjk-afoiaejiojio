//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOKMARKS 10
#define MAX_URL_LENGTH 256
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char url[MAX_URL_LENGTH];
} Bookmark;

typedef struct {
    Bookmark bookmarks[MAX_BOOKMARKS];
    int count;
} BrowserPlugin;

// Function to initialize the browser plugin
void initPlugin(BrowserPlugin *plugin) {
    plugin->count = 0;
    printf("Peaceful Browser Plugin Initialized!\n");
}

// Function to add a bookmark
void addBookmark(BrowserPlugin *plugin, const char *url) {
    if (plugin->count < MAX_BOOKMARKS) {
        strncpy(plugin->bookmarks[plugin->count].url, url, MAX_URL_LENGTH);
        plugin->count++;
        printf("Bookmark added: %s\n", url);
    } else {
        printf("Bookmark limit reached. Can't add more bookmarks.\n");
    }
}

// Function to display all bookmarks
void displayBookmarks(const BrowserPlugin *plugin) {
    printf("Your Bookmarks:\n");
    for (int i = 0; i < plugin->count; i++) {
        printf("%d: %s\n", i + 1, plugin->bookmarks[i].url);
    }
}

// Function to display a peaceful message
void displayMessage(const char *message) {
    printf("\n--- Peaceful Message ---\n");
    printf("%s\n", message);
}

// Main function
int main() {
    BrowserPlugin plugin;
    initPlugin(&plugin);

    displayMessage("Welcome to the tranquil world of browsing!");
    addBookmark(&plugin, "https://www.peacefulwebsite.com");
    addBookmark(&plugin, "https://www.naturelovers.com");

    // Simulate plugin serving during browsing
    while (1) {
        char command[MAX_MESSAGE_LENGTH];
        printf("\nEnter 'show' to display bookmarks or 'exit' to quit: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline character

        if (strcmp(command, "show") == 0) {
            displayBookmarks(&plugin);
            displayMessage("Remember to take deep breaths while browsing!");
        } else if (strcmp(command, "exit") == 0) {
            displayMessage("Goodbye! May you have peaceful browsing experiences.");
            break;
        } else {
            displayMessage("Invalid command. Please try again.");
        }
    }

    return 0;
}