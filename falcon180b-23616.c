//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    char *english;
    char *morse;
} Dictionary;

Dictionary dictionary[] = {
    {"A", ".-"},
    {"B", "-..."},
    {"C", "-.-."},
    {"D", "-.."},
    {"E", "."},
    {"F", "..-."},
    {"G", "--."},
    {"H", "...."},
    {"I", ".."},
    {"J", ".---"},
    {"K", "-.-"},
    {"L", ".-.."},
    {"M", "--"},
    {"N", "-."},
    {"O", "---"},
    {"P", ".--."},
    {"Q", "--.-"},
    {"R", ".-."},
    {"S", "..."},
    {"T", "-"},
    {"U", "..-"},
    {"V", "...-"},
    {"W", ".--"},
    {"X", "-..-"},
    {"Y", "-.--"},
    {"Z", "--.."},
    {"1", ".----"},
    {"2", "..---"},
    {"3", "...--"},
    {"4", "....-"},
    {"5", "....."},
    {"6", "-...."},
    {"7", "--..."},
    {"8", "---.."},
    {"9", "----."},
    {"0", "-----"},
    {".", ".-.-.-"},
    {",", "--..--"},
    {"?", "..--.."},
    {"'", ".----."},
    {"!", "-.-.--"},
    {"/", "-..-."},
    {"(", "-.--.-"},
    {")", "-.--.-"},
    {"&", ".-..."},
    {":", "---..."},
    {"=", "-...-"},
    {"+", ".-.-."},
    {"$", "...-..-"},
    {"@", ".--.-."}
};

int main() {
    char input[1000];
    char *p;
    int i;

    printf("Enter a string to convert to Morse code: ");
    fgets(input, sizeof(input), stdin);

    p = strtok(input, " ");
    while (p!= NULL) {
        for (i = 0; i < sizeof(dictionary) / sizeof(Dictionary); i++) {
            if (strcmp(p, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].morse);
                break;
            }
        }
        p = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}