//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define SHOCKING 7
#define WOW_FACTOR 5
#define AMAZING_LEVEL 10

int main() {
    char *patterns[SHOCKING] = {
        "!!!  H E L L O   W O R L D !!!",
        "______________\\___\\/___\\/_____",
        "|                o          |",
        "|              _\\          |",
        "|             / \\          |",
        "|            /_\\_\\         |",
        "|           /  _  \\        |"
    };

    int i, j, k;
    int len, wow_len;

    printf("\n%s\n", patterns[0]);
    sleep(1);

    for (i = 1; i < SHOCKING; i++) {
        len = strlen(patterns[i]);

        wow_len = len * WOW_FACTOR;

        for (j = 0; j < wow_len; j++) {
            printf("%c", 177);
            usleep(50000);
        }

        printf("\n%s\n", patterns[i]);

        for (j = 0; j < wow_len; j++) {
            printf("%c", 177);
            usleep(50000);
        }
        printf("\n");
    }

    printf("\n%s\n", patterns[SHOCKING - 1]);

    char surprise[AMAZING_LEVEL][30];
    strcpy(surprise[0], "A M A Z I N G   S U R P R I S E");
    strcpy(surprise[1], "S P E C I A L   E F F E C T");
    strcpy(surprise[2], "M O R E   T H A N   W O R D S");
    strcpy(surprise[3], "C A N Y O U   G U E S S   I T ?");

    printf("\n%s\n", surprise[rand() % AMAZING_LEVEL]);

    return 0;
}