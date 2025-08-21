//Gemma-7B DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <string.h>

int main() {
    char str1[] = "This is a string.";
    char str2[] = "A string with numbers: 123.";
    char str3[] = "**Bold text**";
    char str4[] = "~~Striked text~~";

    // Function to remove special characters
    void removeSpecialCharacters(char *str) {
        char *p = str;
        char *q = str;

        while (p = strchr(p, '*'), p) {
            strcspn(q, p);
            q = p + 1;
        }

        str = q;
    }

    // Function to make text bold
    void makeBold(char *str) {
        char *p = str;
        char *q = str;

        while (p = strchr(p, '**'), p) {
            strcspn(q, p);
            sprintf(q, "<b>%s</b>", str);
            q = p + 2;
        }
    }

    // Function to strikethrough text
    void strikethrough(char *str) {
        char *p = str;
        char *q = str;

        while (p = strchr(p, '~~'), p) {
            strcspn(q, p);
            sprintf(q, "<strike>%s</strike>", str);
            q = p + 2;
        }
    }

    // Remove special characters
    removeSpecialCharacters(str1);
    removeSpecialCharacters(str2);

    // Make text bold
    makeBold(str1);
    makeBold(str2);

    // Strikethrough text
    strikethrough(str1);
    strikethrough(str2);

    // Print the modified strings
    printf("%s\n", str1);
    printf("%s\n", str2);

    return 0;
}