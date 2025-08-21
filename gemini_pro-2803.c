//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024

int main(int argc, char *argv[])
{
    FILE *fp;
    char buf[BUFSIZE];
    int len, i, j, k;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    if ((fp = fopen(argv[1], "r")) == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    while ((len = fread(buf, 1, BUFSIZE, fp)) > 0) {
        for (i = 0; i < len; i++) {
            if (buf[i] == '<') {
                j = i + 1;
                while (j < len && buf[j] != '>')
                    j++;
                if (j < len) {
                    buf[j] = '\0';
                    printf("%s\n", &buf[i + 1]);
                    i = j;
                }
            } else if (buf[i] == '&') {
                j = i + 1;
                while (j < len && buf[j] != ';')
                    j++;
                if (j < len) {
                    buf[j] = '\0';
                    printf("%s\n", &buf[i + 1]);
                    i = j;
                }
            } else if (buf[i] == '\n') {
                printf("\n");
            } else {
                printf("%c", buf[i]);
            }
        }
    }

    fclose(fp);

    return EXIT_SUCCESS;
}