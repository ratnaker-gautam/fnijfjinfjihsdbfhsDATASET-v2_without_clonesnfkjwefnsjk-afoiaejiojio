//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Ken Thompson
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_LINE_SIZE 1000
#define MAX_ART_SIZE 100000

int is_art(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void print_art(char* art, int size)
{
    int i, j;
    for (i = 0; i < size; i++) {
        printf("%c", art[i]);
    }
    printf("\n");
}

int main(int argc, char* argv[])
{
    FILE* input_file;
    char line[MAX_LINE_SIZE];
    char art[MAX_ART_SIZE];
    int art_size = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        int line_size = strlen(line);
        int i;
        for (i = 0; i < line_size; i++) {
            if (is_art(line[i])) {
                art[art_size++] = line[i];
            }
        }
        art[art_size] = '\0';
        print_art(art, art_size);
        art_size = 0;
    }

    if (art_size > 0) {
        print_art(art, art_size);
    }

    fclose(input_file);
    return 0;
}