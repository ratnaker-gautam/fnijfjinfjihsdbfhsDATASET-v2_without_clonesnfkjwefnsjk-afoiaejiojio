//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: mind-bending
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<math.h>
#include<time.h>
#include<limits.h>
#include<wctype.h>
#include<wchar.h>
#include<float.h>
#include<errno.h>
#include<assert.h>
#include<complex.h>
#include<tgmath.h>

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_func(const void *a, const void *b) {
    WordCount *wc1 = (WordCount*)a;
    WordCount *wc2 = (WordCount*)b;
    if (wc1->count > wc2->count)
        return -1;
    else if (wc1->count < wc2->count)
        return 1;
    else
        return 0;
}

int main() {
    FILE *fp;
    char ch;
    char word[100];
    int i = 0;
    int count = 0;
    WordCount wc[1000];

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[i] = tolower(ch);
            i++;
        } else {
            word[i] = '\0';
            i = 0;
            count++;
        }
    }

    fclose(fp);

    for (int j = 0; j < count; j++) {
        wc[j].word = malloc(strlen(word) + 1);
        strcpy(wc[j].word, word);
        wc[j].count = 1;
    }

    qsort(wc, count, sizeof(WordCount), compare_func);

    for (int k = 0; k < count; k++) {
        printf("%s: %d\n", wc[k].word, wc[k].count);
    }

    return 0;
}