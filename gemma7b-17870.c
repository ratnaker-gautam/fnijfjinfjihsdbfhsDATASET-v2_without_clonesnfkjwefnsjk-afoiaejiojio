//Gemma-7B DATASET v1.0 Category: File Backup System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void backup_file(char *filename)
{
    FILE *fp, *fp_backup;
    char buffer[MAX_BUFFER_SIZE];
    int read_size, write_size;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return;
    }

    fp_backup = fopen("backup.txt", "a");
    if (fp_backup == NULL)
    {
        perror("Error opening file");
        fclose(fp);
        return;
    }

    while ((read_size = fread(buffer, MAX_BUFFER_SIZE, 1, fp)) > 0)
    {
        write_size = fwrite(buffer, read_size, 1, fp_backup);
        if (write_size != read_size)
        {
            perror("Error writing file");
            fclose(fp);
            fclose(fp_backup);
            return;
        }
    }

    fclose(fp);
    fclose(fp_backup);
}

void restore_file(char *filename)
{
    FILE *fp, *fp_backup;
    char buffer[MAX_BUFFER_SIZE];
    int read_size, write_size;

    fp_backup = fopen("backup.txt", "r");
    if (fp_backup == NULL)
    {
        perror("Error opening file");
        return;
    }

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        fclose(fp_backup);
        return;
    }

    while ((read_size = fread(buffer, MAX_BUFFER_SIZE, 1, fp_backup)) > 0)
    {
        write_size = fwrite(buffer, read_size, 1, fp);
        if (write_size != read_size)
        {
            perror("Error writing file");
            fclose(fp);
            fclose(fp_backup);
            return;
        }
    }

    fclose(fp);
    fclose(fp_backup);
}

int main()
{
    backup_file("my_file.txt");
    restore_file("my_file.txt");

    return 0;
}