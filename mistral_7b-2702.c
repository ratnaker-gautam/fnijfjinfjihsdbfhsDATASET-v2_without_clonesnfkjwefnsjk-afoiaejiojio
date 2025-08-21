//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define DIARY_FILE "diary.txt"
#define LINE_SIZE 256

typedef struct {
    time_t timestamp;
    char entry[LINE_SIZE];
} DiaryEntry;

int main(void) {
    int fd;
    int len;
    struct stat st;
    DiaryEntry *entry_ptr;
    char buffer[LINE_SIZE];
    time_t now;

    // Create or open diary file
    fd = open(DIARY_FILE, O_RDWR | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Get current time
    time(&now);

    // Allocate memory for new entry
    entry_ptr = malloc(sizeof(DiaryEntry));
    if (entry_ptr == NULL) {
        perror("malloc");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Fill new entry with current time and user input
    entry_ptr->timestamp = now;
    fgets(entry_ptr->entry, LINE_SIZE, stdin);
    strtok(entry_ptr->entry, "\n");

    // Write new entry to diary file
    lseek(fd, 0, SEEK_END);
    write(fd, sizeof(DiaryEntry), entry_ptr);

    // Get size of diary file
    fstat(fd, &st);

    // Display size of diary file and number of entries
    printf("Diary file size: %ld bytes, %d entries\n", st.st_size, st.st_size / sizeof(DiaryEntry));

    // Read last entry from diary file
    lseek(fd, -(sizeof(DiaryEntry) + strlen(entry_ptr->entry) + 1), SEEK_END);
    read(fd, buffer, LINE_SIZE);

    // Display last entry
    printf("Last entry:\n%s\n", buffer);

    // Free memory and close diary file
    free(entry_ptr);
    close(fd);

    return EXIT_SUCCESS;
}