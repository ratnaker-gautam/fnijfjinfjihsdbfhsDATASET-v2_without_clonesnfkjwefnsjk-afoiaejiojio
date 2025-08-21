//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    char* input_file = argv[1];
    FILE* file = fopen(input_file, "r");
    
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", input_file);
        return 2;
    }
    
    char* text = NULL;
    size_t len = 0;
    ssize_t read;
    
    while ((read = getline(&text, &len, file))!= -1) {
        char* word = NULL;
        size_t word_len = 0;
        ssize_t read;
        
        while ((read = getline(&word, &word_len, stdin))!= -1) {
            char* pos_word = strtok(word, " ");
            
            while (pos_word!= NULL) {
                int sentiment = 0;
                
                if (strcmp(pos_word, "happy") == 0) {
                    sentiment = 1;
                } else if (strcmp(pos_word, "sad") == 0) {
                    sentiment = -1;
                } else if (strcmp(pos_word, "neutral") == 0) {
                    sentiment = 0;
                }
                
                printf("%s: %d\n", pos_word, sentiment);
                
                pos_word = strtok(NULL, " ");
            }
        }
    }
    
    free(text);
    fclose(file);
    return 0;
}