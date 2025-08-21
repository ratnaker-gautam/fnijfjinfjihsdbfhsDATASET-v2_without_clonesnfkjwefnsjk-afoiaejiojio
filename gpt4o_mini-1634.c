//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024
#define NUM_THREADS 4

pthread_mutex_t lock;
double total_size = 0;

// Function to recursively analyze the size of the directory
void *analyze_directory(void *arg) {
    char *dir_path = (char *)arg;
    DIR *d;
    struct dirent *entry;
    struct stat file_stat;

    d = opendir(dir_path);
    if (d == NULL) {
        fprintf(stderr, "Could not open directory: %s\n", dir_path);
        return NULL;
    }

    while ((entry = readdir(d)) != NULL) {
        char path[MAX_PATH];

        // Skip the current (.) and parent (..) directories
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);
        
        // Get file stats
        if (stat(path, &file_stat) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(file_stat.st_mode)) {
            // Recursively analyze subdirectories in a new thread
            char *new_dir = strdup(path);
            pthread_t tid;
            pthread_create(&tid, NULL, analyze_directory, new_dir);
            pthread_detach(tid);  // Detach thread to terminate on completion
        } else {
            // For regular files, update the size
            pthread_mutex_lock(&lock);
            total_size += file_stat.st_size;
            pthread_mutex_unlock(&lock);
        }
    }

    closedir(d);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    pthread_mutex_init(&lock, NULL);
    
    char *directory = argv[1];
    pthread_t main_thread;

    // Start async disk space analysis
    pthread_create(&main_thread, NULL, analyze_directory, directory);
    
    // Wait for the main thread to finish (custom logic)
    pthread_join(main_thread, NULL);

    // Print the total size
    printf("Total Disk Space Used in Directory '%s': %.2f bytes\n", directory, total_size);

    // Clean up and exit
    pthread_mutex_destroy(&lock);
    return 0;
}