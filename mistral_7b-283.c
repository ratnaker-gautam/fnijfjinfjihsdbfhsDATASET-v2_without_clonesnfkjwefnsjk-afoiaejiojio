//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_BUF 1024
#define PI 3.14159265358979323846
#define PRINT_HEX(x) printf("%02X", (unsigned char) x)

typedef struct {
    int day, month, year;
} birthday_t;

void reverse_string(char *str) {
    int len = strlen(str);
    int i = 0, j = len - 1;
    char tmp;

    while (i < len / 2) {
        tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
        i++;
        j--;
    }
}

void print_birthday(birthday_t birth) {
    char str[MAX_BUF];
    int day_str[3];
    int month_str[3];

    sprintf(str, "%d/%d/%d", birth.day, birth.month, birth.year);
    reverse_string(str);

    sscanf(str, "%d%d%d", &day_str[0], &month_str[0], &day_str[1]);

    printf("Your birthday is %d/%d/%d in normal format, but in reverse order it is %d/%d/%d.\n", birth.day, birth.month, birth.year, day_str[0], month_str[0], day_str[1]);
}

int main(void) {
    int fd, rc, len;
    char buf[MAX_BUF];
    struct stat st;

    fd = open("/etc/passwd", O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    rc = read(fd, buf, MAX_BUF);
    if (rc < 0) {
        perror("Error reading file");
        exit(EXIT_FAILURE);
    }

    close(fd);

    len = strlen(buf);

    printf("The size of the /etc/passwd file is %d bytes.\n", len);

    printf("The first 10 bytes of the /etc/passwd file are:\n");
    printf("----------------------------------------------------\n");
    PRINT_HEX(buf[0]);
    PRINT_HEX(buf[1]);
    PRINT_HEX(buf[2]);
    PRINT_HEX(buf[3]);
    PRINT_HEX(buf[4]);
    PRINT_HEX(buf[5]);
    PRINT_HEX(buf[6]);
    PRINT_HEX(buf[7]);
    PRINT_HEX(buf[8]);
    PRINT_HEX(buf[9]);
    printf("\n");

    birthday_t mine = {17, 10, 1997};
    print_birthday(mine);

    return EXIT_SUCCESS;
}