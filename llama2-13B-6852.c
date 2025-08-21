//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <utime.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARRAY_SIZE 64

int main(void) {
    char *text = "/path/to/your/text.txt";
    char *search_word = "SORRY";
    char *replace_word = "Apologies";
    int fd;
    struct stat stat_buf;
    off_t offset;
    size_t bytes_read;
    char line[MAX_LINE_LENGTH];
    char *line_ptr;
    int count = 0;

    // Open the file in read-write mode
    fd = open(text, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Stat the file to get its size
    if (fstat(fd, &stat_buf) == -1) {
        perror("Error stat'ing file");
        close(fd);
        return 1;
    }

    // Calculate the offset of the first occurrence of the search word
    offset = lseek(fd, 0, SEEK_SET);
    if (offset == -1) {
        perror("Error seeking to beginning of file");
        close(fd);
        return 1;
    }

    // Read the file line by line
    while ((bytes_read = read(fd, line, MAX_LINE_LENGTH)) > 0) {
        line_ptr = line;
        // Check if the current line contains the search word
        if (strstr(line_ptr, search_word) != NULL) {
            // Replace the search word with the replace word
            strreplace(line_ptr, search_word, replace_word);
            // Update the line in the file
            if (write(fd, line, bytes_read) == -1) {
                perror("Error writing to file");
                close(fd);
                return 1;
            }
            count++;
        }
    }

    // Check if there were any replacements made
    if (count > 0) {
        printf("Replaced %d occurrences of %s with %s\n", count, search_word, replace_word);
    } else {
        printf("No occurrences of %s found\n", search_word);
    }

    // Close the file
    close(fd);

    return 0;
}

// Helper function to replace a string in a line
void strreplace(char *line, const char *search, const char *replace) {
    char *ptr = strstr(line, search);
    if (ptr != NULL) {
        size_t len = strlen(replace);
        memmove(ptr, replace, len + 1);
    }
}