//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>

#define BUF_SIZE 512
#define MAX_LINE_LENGTH 1024

int main()
{
    char buf[BUF_SIZE];
    char filename[] = "romantic.txt";
    int file_fd;
    struct stat stat_buf;

    if (stat(filename, &stat_buf) == -1)
    {
        perror("stat");
        exit(EXIT_FAILURE);
    }

    file_fd = open(filename, O_RDONLY);
    if (file_fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    while (fgets(buf, sizeof(buf), stdin)!= NULL)
    {
        printf("Enter your romantic poem: ");
        fflush(stdout);
        fgets(buf, sizeof(buf), stdin);
        fflush(stdin);
        char *word = strtok(buf, " \n\r");

        while (word!= NULL)
        {
            int count = 0;
            char *word_copy = (char *)malloc(strlen(word) + 1);
            strcpy(word_copy, word);

            while (*word!= '\0')
            {
                if (islower(*word))
                {
                    int i = 0;
                    while (word[i]!= '\0')
                    {
                        if (tolower(word[i]) == *word)
                        {
                            word_copy[count++] = word[i];
                        }
                        i++;
                    }
                }
                word++;
            }

            if (strcmp(word_copy, "love") == 0)
            {
                printf("Love is in the air!\n");
            }
            else if (strcmp(word_copy, "romantic") == 0)
            {
                printf("This poem is romantic!\n");
            }
            else if (strcmp(word_copy, "romance") == 0)
            {
                printf("The poem is full of romance!\n");
            }
            else
            {
                printf("I can't find the word '%s' in your poem.\n", word_copy);
            }

            free(word_copy);
            word = strtok(NULL, " \n\r");
        }

        printf("\n");
    }

    close(file_fd);
    exit(EXIT_SUCCESS);
}