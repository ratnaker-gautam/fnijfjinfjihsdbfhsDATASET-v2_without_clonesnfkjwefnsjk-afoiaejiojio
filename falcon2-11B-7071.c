//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

int main() {
    char* file_name = "data.txt";
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Unable to open file.\n");
        return 1;
    }

    char line[100];
    int num_lines = 0;
    while (fgets(line, sizeof(line), file)) {
        num_lines++;
    }
    fclose(file);

    file = fopen(file_name, "r");
    int num_words[100];
    for (int i = 0; i < num_lines; i++) {
        int num_words_in_line = 0;
        while (fgets(line, sizeof(line), file)!= NULL) {
            int len = strlen(line);
            for (int j = 0; j < len; j++) {
                if (isalpha(line[j])) {
                    num_words_in_line++;
                }
            }
            fseek(file, -1, SEEK_CUR);
            num_words[i] = num_words_in_line;
        }
    }
    fclose(file);

    for (int i = 0; i < num_lines; i++) {
        for (int j = 0; j < num_lines; j++) {
            int num_shared_words = 0;
            for (int k = 0; k < num_words[i]; k++) {
                if (num_words[i] == num_words[j]) {
                    num_shared_words++;
                }
            }
            printf("Line %d and Line %d share %d words.\n", i, j, num_shared_words);
        }
    }

    return 0;
}