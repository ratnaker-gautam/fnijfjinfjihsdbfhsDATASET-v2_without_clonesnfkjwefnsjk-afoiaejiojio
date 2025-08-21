//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void fetch_page(const char* url) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "wget -q -O - %s", url);
    FILE* pipe = popen(command, "r");
    if (!pipe) {
        perror("popen failed");
        return;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        printf("%s", buffer);
    }
    pclose(pipe);
}

void show_help() {
    printf("Simple Terminal Browser \n");
    printf("Usage: browser [URL] \n");
    printf("Commands: \n");
    printf("  q         - Quit\n");
    printf("  h         - Help\n");
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s [URL]\n", argv[0]);
        return 1;
    }

    const char* url = argv[1];
    char command[BUFFER_SIZE];

    while (1) {
        printf("Fetching %s...\n", url);
        fetch_page(url);
        printf("\nType 'h' for help, or 'q' to quit: ");

        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("Error reading input.\n");
            continue;
        }

        if (command[0] == 'q') {
            break;
        } else if (command[0] == 'h') {
            show_help();
        } else {
            printf("Unknown command.\n");
        }

        usleep(500000); // Small delay for user input
    }

    printf("Exiting browser.\n");
    return 0;
}