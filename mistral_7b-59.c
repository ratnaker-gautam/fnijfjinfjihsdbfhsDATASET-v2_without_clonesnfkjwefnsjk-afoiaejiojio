//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_CHAR 256
#define MAX_LINE 1024

void print_welcome_message() {
    printf("\n*****************************************************************\n");
    printf("*                                                               *\n");
    printf("*      Welcome to the C Programming Masterclass!                *\n");
    printf("*                                                               *\n");
    printf("*****************************************************************\n");
}

int main(int argc, char *argv[]) {
    print_welcome_message();

    int number = 0;
    int i = 0;
    char str[MAX_LINE] = {0};

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while ((fgets(str, MAX_LINE, fp)) != NULL) {
        number++;
        printf("\nLine %d: ", number);
        for (i = 0; str[i] != '\0'; i++) {
            if (str[i] == '\n') {
                printf("\n%c", str[i]);
                i++;
                break;
            }
            printf("%c", str[i]);
        }
    }

    fclose(fp);

    printf("\nTotal lines read: %d\n", number);

    return 0;
}