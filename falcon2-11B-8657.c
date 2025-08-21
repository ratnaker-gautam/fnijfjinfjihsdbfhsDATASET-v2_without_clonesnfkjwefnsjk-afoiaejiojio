//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    
    char line[100];
    int count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        count++;
        if (strlen(line) < 10) {
            printf("%s", line);
        } else {
            int i;
            int j;
            int max_freq = 0;
            int max_index = -1;
            char word[10];
            for (i = 0; i < strlen(line); i++) {
                if (isalpha(line[i])) {
                    word[i] = line[i];
                } else {
                    word[i] = '\0';
                    break;
                }
            }
            
            for (j = 0; j < strlen(word); j++) {
                char ch = word[j];
                int count_ch = 0;
                for (i = 0; i < strlen(line); i++) {
                    if (line[i] == ch) {
                        count_ch++;
                    }
                }
                if (count_ch > max_freq) {
                    max_freq = count_ch;
                    max_index = j;
                }
            }
            printf(" ");
            printf("%c", word[max_index]);
        }
    }
    printf("\n");
    fclose(file);
    return 0;
}