//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_URL_LENGTH 256

typedef struct {
    char *text;
    char *url;
    int is_link;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char url[MAX_URL_LENGTH];
    char *word;
    Word *words;
    int num_words;
    int i;

    if (argc!= 3) {
        printf("Usage: %s <filename> <url>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Could not open file: %s\n", argv[1]);
        return 1;
    }

    num_words = 0;
    words = malloc(sizeof(Word) * MAX_WORD_LENGTH);

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Error: Word is too long\n");
                return 1;
            }
            if (num_words >= MAX_WORD_LENGTH) {
                printf("Error: Too many words\n");
                return 1;
            }
            words[num_words].text = strdup(word);
            words[num_words].is_link = 0;
            num_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    for (i = 0; i < num_words; i++) {
        if (strlen(words[i].text) > MAX_URL_LENGTH) {
            printf("Error: Word is too long\n");
            return 1;
        }
        if (strstr(words[i].text, argv[2])!= NULL) {
            strcpy(url, argv[2]);
            words[i].url = strdup(url);
            words[i].is_link = 1;
        }
    }

    printf("<html>\n");
    printf("<head>\n");
    printf("<title>%s</title>\n", argv[1]);
    printf("</head>\n");
    printf("<body>\n");

    for (i = 0; i < num_words; i++) {
        if (words[i].is_link) {
            printf("<a href=\"%s\">%s</a> ", words[i].url, words[i].text);
        } else {
            printf("%s ", words[i].text);
        }
    }

    printf("</body>\n");
    printf("</html>\n");

    return 0;
}