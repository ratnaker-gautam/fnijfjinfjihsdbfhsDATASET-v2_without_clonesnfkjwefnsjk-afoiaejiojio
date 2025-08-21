//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRINGS 50
#define MAX_CHARS 100

typedef struct {
    char str[MAX_CHARS];
    int len;
} string_t;

void swap_strings(string_t *a, string_t *b) {
    string_t temp = *a;
    *a = *b;
    *b = temp;
}

void sort_strings(string_t strings[], int count) {
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (strings[j].len > strings[j + 1].len) {
                swap_strings(&strings[j], &strings[j + 1]);
            } else if (strings[j].len == strings[j + 1].len) {
                int k;
                for (k = 0; strings[j].str[k] != '\0' && strings[j + 1].str[k] != '\0'; k++) {
                    if (isalpha(strings[j].str[k]) && isalpha(strings[j + 1].str[k]) && tolower(strings[j].str[k]) > tolower(strings[j + 1].str[k])) {
                        swap_strings(&strings[j], &strings[j + 1]);
                        break;
                    }
                    if (!isalpha(strings[j].str[k]) && !isalpha(strings[j + 1].str[k])) {
                        if (strings[j].str[k] > strings[j + 1].str[k]) {
                            swap_strings(&strings[j], &strings[j + 1]);
                            break;
                        }
                    }
                    if (isalpha(strings[j].str[k]) && !isalpha(strings[j + 1].str[k])) {
                        swap_strings(&strings[j], &strings[j + 1]);
                        break;
                    }
                }
            }
        }
    }
}

int main() {
    string_t strings[MAX_STRINGS] = {0};
    int i, count = 0;
    char input[MAX_CHARS];

    printf("Enter up to %d strings (empty line to finish):\n", MAX_STRINGS);

    while (1) {
        printf("String %d: ", count + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) > MAX_CHARS - 1) {
            printf("String too long! Maximum length is %d.\n", MAX_CHARS - 1);
            continue;
        }

        strcpy(strings[count].str, input);
        strings[count].len = strlen(input);
        count++;

        if (strcmp(input, "") == 0) {
            break;
        }
    }

    sort_strings(strings, count);

    printf("\nSorted strings:\n");

    for (i = 0; i < count; i++) {
        printf("%s\n", strings[i].str);
    }

    return 0;
}