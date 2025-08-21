//MISTRAL-7B DATASET v1.0 Category: Disk space analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUF_SIZE 4096
#define MAX_PATH_LEN 1024

typedef struct {
    char name[MAX_PATH_LEN];
    off_t size;
    int is_dir;
} Node;

Node *current_node;
Node stack[BUF_SIZE];
int top = 0;

void dfs(const char *path) {
    DIR *dir;
    struct dirent *entry;
    struct stat st;

    current_node->name[strlen(path)] = '/';
    strcpy(current_node->name + strlen(path) + 1, entry->d_name);

    if (stat(path, &st) == -1) {
        perror("Error reading directory");
        return;
    }

    current_node->size = st.st_size;
    current_node->is_dir = S_ISDIR(st.st_mode);

    if (current_node->is_dir) {
        printf("%s (%ld bytes):\n", current_node->name, current_node->size);
        dir = opendir(path);
        if (dir != NULL) {
            while ((entry = readdir(dir)) != NULL) {
                if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                    continue;

                snprintf(current_node->name, MAX_PATH_LEN, "%s/%s", path, entry->d_name);
                stack[top++] = *current_node;
                dfs(current_node->name);
                top--;
            }
            closedir(dir);
        }
    } else {
        printf("%s (%ld bytes)\n", current_node->name, current_node->size);
    }
}

int main() {
    current_node = malloc(sizeof(Node));
    if (current_node == NULL) {
        perror("Error allocating memory");
        return 1;
    }

    if (chdir("/") != 0) {
        perror("Error changing directory");
        free(current_node);
        return 1;
    }

    stack[top++] = *current_node;
    dfs(current_node->name);

    free(current_node);
    return 0;
}