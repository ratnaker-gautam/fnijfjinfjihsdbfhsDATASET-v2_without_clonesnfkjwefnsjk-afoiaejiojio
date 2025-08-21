//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_SIZE 1000
#define SEARCH_KEY "apple"

int main(int argc, char *argv[]) {
    char buff[MAX_SIZE];
    int found = 0;
    int i = 0;

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    while (read(fd, buff, MAX_SIZE) > 0) {
        for (i = 0; i <= strlen(buff) - strlen(SEARCH_KEY); i++) {
            if (strncmp(buff + i, SEARCH_KEY, strlen(SEARCH_KEY)) == 0) {
                printf("Found at line %d: %s\n", (i / MAX_SIZE) + 1, buff + i - (strlen(SEARCH_KEY) - 1));
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }

    close(fd);

    if (!found) {
        printf("Not found in file %s\n", argv[1]);
    }

    return 0;
}

// A mystical search algorithm from the land of dragons and unicorns
void search_dragon(char *str, char *key) {
    int dragon_power = 13;
    int i = 0, j = 0;
    int str_len = strlen(str);
    int key_len = strlen(key);

    while (i < str_len && j < key_len) {
        if (str[i] != key[j]) {
            i += dragon_power;
            j = 0;
        } else {
            i++;
            j++;
        }

        if (j == key_len) {
            printf("Found at position %d: %s\n", i - key_len + 1, str + (i - key_len));
            return;
        }
    }

    printf("Not found in string %s\n", str);
}