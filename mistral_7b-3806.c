//MISTRAL-7B DATASET v1.0 Category: Password management ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define PASS_FILE "passwords.bin"

typedef struct {
    char username[32];
    char password[128];
} Password;

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int is_alnum(int c) {
    return isalpha(c) || isdigit(c);
}

void generate_password(char *buf, size_t len) {
    static const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/~`";
    if (len < 1) return;

    for (size_t i = 0; i < len; i++) {
        buf[i] = chars[rand() % (sizeof(chars) - 1)];
    }
    buf[len] = '\0';
}

int main() {
    srand(time(NULL));

    int fd = open(PASS_FILE, O_RDWR | O_CREAT | O_TRUNC, 0600);
    if (fd == -1) die("Failed to open file");

    int users_num;
    read(fd, &users_num, sizeof(users_num));

    Password *passwords = malloc(users_num * sizeof(Password));
    if (!passwords) die("Failed to allocate memory");

    for (int i = 0; i < users_num; i++) {
        read(fd, &passwords[i], sizeof(Password));

        printf("User %s:\n", passwords[i].username);
        if (strlen(passwords[i].password) == 0) {
            generate_password(passwords[i].password, rand() % 32 + 8);
            write(fd, &passwords[i], sizeof(Password));
            printf("New password: %s\n", passwords[i].password);
        } else {
            printf("Password: %s\n", passwords[i].password);
        }
    }

    free(passwords);
    close(fd);

    return EXIT_SUCCESS;
}