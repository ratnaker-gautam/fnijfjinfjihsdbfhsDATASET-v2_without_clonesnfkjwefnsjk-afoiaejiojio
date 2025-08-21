//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILE_SIZE 1024 * 1024

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];

    // Open the file
    int fd = open(filename, O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        return 1;
    }

    // Get the file size
    struct stat st;
    if (fstat(fd, &st) == -1)
    {
        perror("fstat");
        close(fd);
        return 1;
    }

    if (st.st_size > MAX_FILE_SIZE)
    {
        printf("File is too large to scan\n");
        close(fd);
        return 1;
    }

    // Read the file into memory
    char *file_data = malloc(st.st_size);
    if (file_data == NULL)
    {
        perror("malloc");
        close(fd);
        return 1;
    }

    if (read(fd, file_data, st.st_size) != st.st_size)
    {
        perror("read");
        free(file_data);
        close(fd);
        return 1;
    }

    close(fd);

    // Scan the file for viruses
    int found_virus = 0;
    for (int i = 0; i < st.st_size; i++)
    {
        if (file_data[i] == 'V')
        {
            found_virus = 1;
            break;
        }
    }

    // Print the results
    if (found_virus)
    {
        printf("Virus found in file %s\n", filename);
    }
    else
    {
        printf("No virus found in file %s\n", filename);
    }

    free(file_data);

    return 0;
}