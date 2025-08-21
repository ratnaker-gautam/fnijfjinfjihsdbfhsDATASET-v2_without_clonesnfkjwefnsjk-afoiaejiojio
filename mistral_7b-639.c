//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define BUFFER_SIZE 1024

void process_line(char *line) {
    char word[MAX_WORD_LEN][MAX_WORD_LEN + 1];
    int i = 0, j = 0;
    char *token;

    strcpy(word[0], "");

    token = strtok(line, " ");
    while (token != NULL) {
        if (j > MAX_WORD_LEN - 1) {
            fprintf(stderr, "Word too long: %s\n", line);
            exit(1);
        }
        strcpy(word[j], token);
        for (i = 0; word[j][i] != '\0'; i++) {
            word[j][i] = toupper(word[j][i]);
        }
        token = strtok(NULL, " ");
        j++;
    }

    word[j][0] = '\0';

    for (i = 0; i <= j; i++) {
        printf("%s%s", word[i], (i < j) ? " " : "\n");
    }
}

int main(int argc, char **argv) {
    FILE *fp_in, *fp_out;
    char buffer[BUFFER_SIZE];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    fp_in = fopen(argv[1], "r");
    if (fp_in == NULL) {
        perror("Error opening input file");
        return 1;
    }

    fp_out = fopen(argv[2], "w");
    if (fp_out == NULL) {
        perror("Error opening output file");
        fclose(fp_in);
        return 1;
    }

    while (fgets(buffer, BUFFER_SIZE, fp_in) != NULL) {
        process_line(buffer);
        fputs(buffer, fp_out);
    }

    fclose(fp_in);
    fclose(fp_out);

    return 0;
}