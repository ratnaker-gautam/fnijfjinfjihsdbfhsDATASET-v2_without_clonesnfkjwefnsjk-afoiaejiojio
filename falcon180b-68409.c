//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: distributed
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_LINE 1000

char line[MAX_LINE];

void read_file(FILE* file) {
    char ch;
    int in_tag = 0, depth = 0;
    while(fgets(line, MAX_LINE, file)!= NULL) {
        int i = 0;
        while(isspace(line[i])) {
            i++;
        }
        if(line[i] == '<') {
            if(in_tag) {
                printf("</%s>", line+1);
            } else {
                printf("<%s", line+1);
            }
            in_tag = 1;
        } else if(line[i] == '>') {
            in_tag = 0;
        } else if(line[i] == '&') {
            printf("&amp;");
        } else if(line[i] == '<') {
            printf("&lt;");
        } else if(line[i] == '>') {
            printf("&gt;");
        } else if(line[i] == '"') {
            printf("&quot;");
        } else {
            printf("%c", line[i]);
        }
    }
}

int main(int argc, char* argv[]) {
    if(argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    FILE* input_file = fopen(argv[1], "r");
    if(input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }
    FILE* output_file = fopen(argv[2], "w");
    if(output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }
    read_file(input_file);
    fclose(input_file);
    fclose(output_file);
    return 0;
}