//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_TEMP_LENGTH 5

typedef struct {
    char input[MAX_LINE_LENGTH];
    char output[MAX_LINE_LENGTH];
} Line;

int main() {
    Line line;
    char c;
    int i = 0;
    int j = 0;

    while((c = getchar())!= EOF) {
        if(i == MAX_LINE_LENGTH) {
            printf("Error: Input line too long.\n");
            exit(1);
        }
        if(c == '\n') {
            line.input[i] = '\0';
            break;
        }
        if(isdigit(c)) {
            line.input[i++] = c;
        } else if(isalpha(c)) {
            line.input[i++] = tolower(c);
        } else {
            printf("Error: Invalid input.\n");
            exit(1);
        }
    }

    if(i == 0) {
        printf("Error: Input line is empty.\n");
        exit(1);
    }

    if(strncmp(line.input, "celsius", 7) == 0) {
        strcpy(line.output, "fahrenheit");
    } else if(strncmp(line.input, "fahrenheit", 9) == 0) {
        strcpy(line.output, "celsius");
    } else {
        printf("Error: Invalid input.\n");
        exit(1);
    }

    printf("Input: %s\n", line.input);
    printf("Output: %s\n", line.output);

    return 0;
}