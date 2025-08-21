//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

int main() {
    FILE *fp;
    char line[MAX_LEN];
    char word[MAX_LEN];
    int count[26] = {0};
    char *freq[26] = {"", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", ""};

    if ( (fp = fopen("log.txt", "r")) == NULL ) {
        fprintf(stderr, "Could not open log file\n");
        exit(1);
    }

    while ( fgets(line, sizeof(line), fp)!= NULL ) {
        char *p = strtok(line, " ");
        while ( p!= NULL ) {
            if ( isalpha(p[0]) ) {
                word[0] = p[0];
                word[1] = '\0';
                int index = (int)word[0] - 97;
                if ( count[index] > 0 ) {
                    freq[index] = realloc(freq[index], (count[index] + 1) * sizeof(char*));
                    freq[index][count[index]] = p;
                    count[index]++;
                }
                else {
                    freq[index] = (char*)malloc(count[index] * sizeof(char*));
                    freq[index][count[index]] = p;
                    count[index]++;
                }
            }
            p = strtok(NULL, " ");
        }
    }

    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) {
            printf("%c: %s\n", i+97, freq[i]);
        }
    }

    fclose(fp);
    return 0;
}