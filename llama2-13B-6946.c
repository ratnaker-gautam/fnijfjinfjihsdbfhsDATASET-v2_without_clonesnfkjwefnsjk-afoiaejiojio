//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>

#define MAX_WORD_LEN 20
#define MAX_PATH 1024

struct node {
    char *word;
    int freq;
    struct node *next;
};

struct node *root;

void count_words(char *path) {
    // Check if the path is empty
    if (path[0] == '\0') {
        return;
    }

    // Iterate over the directory entries
    DIR *dirp = opendir(path);
    if (dirp == NULL) {
        perror("Error opening directory");
        return;
    }

    // Get the directory entries
    struct dirent *entry;
    while ((entry = readdir(dirp)) != NULL) {
        // Skip over . and ..
        if (entry->d_name[0] == '.' && (entry->d_name[1] == '\0' || entry->d_name[1] == '.')) {
            continue;
        }

        // Count the words in the current directory entry
        char *file_path = malloc(strlen(path) + strlen(entry->d_name) + 2);
        sprintf(file_path, "%s/%s", path, entry->d_name);
        count_words(file_path);

        // Free the memory
        free(file_path);
    }

    // Close the directory
    closedir(dirp);
}

int main() {
    // Set the root node to NULL
    root = NULL;

    // Count the words in the current directory
    char *cur_dir = "/home/user/Documents";
    count_words(cur_dir);

    // Print the word count
    printf("Word count for %s:\n", cur_dir);
    print_word_count(root);

    return 0;
}

void print_word_count(struct node *node) {
    // Print the word and its frequency
    printf("%-20s %d\n", node->word, node->freq);

    // Recursively print the word count for the next node
    if (node->next != NULL) {
        print_word_count(node->next);
    }
}