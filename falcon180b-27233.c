//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define VIRUS_SIGNATURE "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_LENGTH 68

int is_infected(char* file_path)
{
    FILE* file;
    char buffer[BUFFER_SIZE];
    int found = 0;

    file = fopen(file_path, "rb");
    if (file == NULL)
    {
        printf("Error opening file: %s\n", file_path);
        return -1;
    }

    while (fread(buffer, sizeof(char), BUFFER_SIZE, file) > 0)
    {
        for (int i = 0; i < BUFFER_SIZE - VIRUS_SIGNATURE_LENGTH; i++)
        {
            if (memcmp(buffer + i, VIRUS_SIGNATURE, VIRUS_SIGNATURE_LENGTH) == 0)
            {
                found = 1;
                break;
            }
        }

        if (found)
        {
            break;
        }
    }

    fclose(file);

    if (found)
    {
        printf("Virus found in file: %s\n", file_path);
        return 1;
    }
    else
    {
        printf("File is clean: %s\n", file_path);
        return 0;
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char* file_path = argv[1];
    struct stat file_stat;

    if (stat(file_path, &file_stat) == -1)
    {
        printf("Error getting file information: %s\n", file_path);
        return -1;
    }

    if (!S_ISREG(file_stat.st_mode))
    {
        printf("File is not a regular file: %s\n", file_path);
        return -1;
    }

    if (is_infected(file_path))
    {
        return 1;
    }

    return 0;
}