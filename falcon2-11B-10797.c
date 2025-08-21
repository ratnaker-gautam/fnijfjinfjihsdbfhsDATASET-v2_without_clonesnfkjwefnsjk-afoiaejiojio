//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: synchronous
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

void beautify(char* str, int len) {
    int i, j, k;
    char ch;

    for (i = 0, j = 0, k = 0; i < len;) {
        if (str[i] == '{') {
            while (str[i]!= '}') {
                i++;
            }
            printf("{");
            i++;
            k++;
        } else if (str[i] == '}') {
            printf("}");
            i++;
            k++;
        } else if (str[i] == '[') {
            while (str[i]!= ']') {
                i++;
            }
            printf("[");
            i++;
            k++;
        } else if (str[i] == ']') {
            printf("]");
            i++;
            k++;
        } else if (str[i] == '"') {
            while (str[i]!= '"') {
                i++;
            }
            printf("\"\"");
            i++;
            k++;
        } else if (str[i] == '\n') {
            printf("\n");
            i++;
            k++;
        } else {
            printf("%c", str[i]);
            i++;
            k++;
        }
    }

    printf("\n");
}

int main() {
    char str[MAX_LEN] = "{'a': 1, 'b': 2, 'c': 3}";
    int len = strlen(str);

    printf("Original: %s\n", str);
    beautify(str, len);

    return 0;
}