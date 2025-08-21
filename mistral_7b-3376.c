//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_PALINDROME_LENGTH 10000
#define BUFFER_SIZE 1024

typedef struct {
    char str[MAX_PALINDROME_LENGTH];
    int len;
} Palindrome;

void reverse_string(char *str, int len) {
    int i, j;
    char tmp;

    for (i = 0, j = len - 1; i < len / 2; ++i, --j) {
        tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
    }
}

int is_palindrome(char *str, int len) {
    int i;

    for (i = 0; i < len / 2; ++i) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int fd, i, j, count = 0;
    char buf[BUFFER_SIZE], *str, *token;
    Palindrome palindromes[10000];

    fd = open("palindromes.txt", O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    while (read(fd, buf, BUFFER_SIZE) > 0) {
        str = buf;

        while ((token = strtok(str, " \t\n")) != NULL) {
            if (strlen(token) > MAX_PALINDROME_LENGTH) {
                continue;
            }

            strcpy(palindromes[count].str, token);
            palindromes[count].len = strlen(token);

            count++;
        }
    }

    close(fd);

    for (i = 0; i < count; ++i) {
        reverse_string(palindromes[i].str, palindromes[i].len);

        if (is_palindrome(palindromes[i].str, palindromes[i].len)) {
            printf("%s is a palindrome\n", palindromes[i].str);
        } else {
            printf("%s is not a palindrome\n", palindromes[i].str);
        }
    }

    return 0;
}