//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define VIRUS_SIGNATURE_1 "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_2 "W97M.Downloader.gen"
#define VIRUS_SIGNATURE_3 "JS.Trojan.Crypt.AN"

int is_virus(char* buffer, int buffer_size)
{
    char* virus_signature_1 = VIRUS_SIGNATURE_1;
    char* virus_signature_2 = VIRUS_SIGNATURE_2;
    char* virus_signature_3 = VIRUS_SIGNATURE_3;

    if (buffer_size >= strlen(virus_signature_1) &&
        memcmp(buffer, virus_signature_1, strlen(virus_signature_1)) == 0)
    {
        return 1;
    }

    if (buffer_size >= strlen(virus_signature_2) &&
        memcmp(buffer, virus_signature_2, strlen(virus_signature_2)) == 0)
    {
        return 1;
    }

    if (buffer_size >= strlen(virus_signature_3) &&
        memcmp(buffer, virus_signature_3, strlen(virus_signature_3)) == 0)
    {
        return 1;
    }

    return 0;
}

void scan_file(char* file_path)
{
    FILE* file = fopen(file_path, "r");
    if (file == NULL)
    {
        printf("Error: Could not open file '%s'\n", file_path);
        return;
    }

    char buffer[MAX_FILE_SIZE];
    int buffer_size = fread(buffer, 1, MAX_FILE_SIZE, file);
    if (ferror(file))
    {
        printf("Error: Could not read file '%s'\n", file_path);
        fclose(file);
        return;
    }

    int is_infected = is_virus(buffer, buffer_size);
    if (is_infected)
    {
        printf("Virus found in file '%s'\n", file_path);
    }
    else
    {
        printf("File '%s' is clean\n", file_path);
    }

    fclose(file);
}

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char* file_path = argv[1];
    scan_file(file_path);

    return 0;
}