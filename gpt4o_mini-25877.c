//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_URL_LENGTH 2048
#define PLUGIN_NAME "Custom Homepage Plugin"
#define CONFIG_FILE "homepage_config.txt"

void save_homepage(const char *url) {
    int fd = open(CONFIG_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Error opening config file");
        return;
    }
    write(fd, url, strlen(url));
    close(fd);
    printf("Homepage URL saved: %s\n", url);
}

void load_homepage(char *url, size_t size) {
    int fd = open(CONFIG_FILE, O_RDONLY);
    if (fd == -1) {
        perror("Error opening config file");
        strncpy(url, "https://default.homepage", size);
        return;
    }
    read(fd, url, size - 1);
    url[size - 1] = '\0'; // Ensure null-termination
    close(fd);
    printf("Homepage URL loaded: %s\n", url);
}

void display_menu() {
    printf("Welcome to %s\n", PLUGIN_NAME);
    printf("1. Set Homepage\n");
    printf("2. Exit\n");
    printf("Choose an option: ");
}

void set_homepage() {
    char url[MAX_URL_LENGTH];

    printf("Enter the new homepage URL: ");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = 0; // Remove newline character

    save_homepage(url);
    printf("Homepage has been updated successfully to: %s\n", url);
}

int main() {
    char selected_option;
    char homepage_url[MAX_URL_LENGTH];

    // Load the existing homepage
    load_homepage(homepage_url, sizeof(homepage_url));

    while (1) {
        display_menu();
        selected_option = getchar();
        while (getchar() != '\n'); // Clear newline from buffer

        if (selected_option == '1') {
            set_homepage();
        } else if (selected_option == '2') {
            printf("Exiting plugin. Current homepage URL: %s\n", homepage_url);
            break;
        } else {
            printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}