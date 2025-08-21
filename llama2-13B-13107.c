//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_STORY_LEN 1024
#define MAX_TALES 10

struct tale {
    char *name;
    char *story;
};

int main() {
    // Initialize the story buffer
    char story[MAX_STORY_LEN];
    memset(story, 0, MAX_STORY_LEN);

    // Open the story file
    int fd = open("thompsons_tales.story", O_RDONLY);
    if (fd == -1) {
        perror("Error opening story file");
        return 1;
    }

    // Read the story from the file
    read(fd, story, MAX_STORY_LEN);

    // Close the story file
    close(fd);

    // Initialize the tale buffer
    struct tale tales[MAX_TALES];
    memset(tales, 0, sizeof(tales));

    // Open the tale files
    for (int i = 0; i < MAX_TALES; i++) {
        tales[i].name = malloc(10);
        strcpy(tales[i].name, "tale");
        sprintf(tales[i].name, "%d", i + 1);

        int tfd = open(tales[i].name, O_RDONLY);
        if (tfd == -1) {
            perror("Error opening tale file");
            return 1;
        }

        // Read the tale from the file
        read(tfd, &tales[i].story, MAX_STORY_LEN);

        // Close the tale file
        close(tfd);
    }

    // Tell the tales
    for (int i = 0; i < MAX_TALES; i++) {
        printf("Tale %d: %s\n", i + 1, tales[i].story);
    }

    // Clean up
    for (int i = 0; i < MAX_TALES; i++) {
        free(tales[i].name);
    }

    return 0;
}