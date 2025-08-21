//Falcon-180B DATASET v1.0 Category: System administration ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

int main()
{
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    char *ptr;
    int count = 0;

    if ((fp = fopen("example.txt", "r")) == NULL)
    {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL)
    {
        count = 0;
        ptr = strtok(line, " ");
        while (ptr!= NULL)
        {
            if (strlen(ptr) > MAX_WORD_SIZE)
            {
                printf("Error: Word is too long.\n");
                exit(1);
            }
            strcpy(word, ptr); // copy word into buffer
            printf("%s\n", word);
            count++;
            ptr = strtok(NULL, " ");
        }
    }

    fclose(fp);

    if (count == 0)
    {
        printf("Error: File is empty.\n");
        exit(1);
    }

    return 0;
}