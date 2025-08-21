//Falcon-180B DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_TOKENS 100

typedef struct {
    char *str;
    int len;
} str_t;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *p;
    int n;
    str_t tokens[MAX_TOKENS];
    int num_tokens;
    char *subject, *from, *to;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <email_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        p = line;
        n = 0;
        while (*p!= '\0' && n < MAX_TOKENS) {
            if (isspace(*p)) {
                *p = '\0';
                n++;
            }
            p++;
        }

        num_tokens = n;
        for (int i = 0; i < num_tokens; i++) {
            tokens[i].str = line;
            tokens[i].len = strlen(tokens[i].str);
        }

        subject = tokens[0].str;
        from = tokens[1].str;
        to = tokens[2].str;

        printf("Subject: %s\n", subject);
        printf("From: %s\n", from);
        printf("To: %s\n", to);
        printf("------------------------\n");
        printf("%s\n", line);
        printf("\n");
    }

    fclose(fp);
    return 0;
}