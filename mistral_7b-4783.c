//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define STR_LEN 100
#define CHAR_SET_SIZE 26

char char_set[CHAR_SET_SIZE] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z' };

void generate_random_string(char *str) {
    srand(time(NULL));
    for (int i = 0; i < STR_LEN; i++) {
        str[i] = char_set[rand() % CHAR_SET_SIZE];
    }
    str[STR_LEN] = '\0';
}

int count_char(char *str, char c) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == c) {
            count++;
        }
    }
    return count;
}

float get_frequency(char *str, char c) {
    return (float)count_char(str, c) / STR_LEN;
}

void print_statistics(char *str) {
    int total_char = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        total_char++;
    }

    printf("String Length: %d\n", STR_LEN);
    printf("Total Characters: %d\n", total_char);
    printf("Unique Characters: %d\n", CHAR_SET_SIZE);

    printf("\nCharacter Frequencies:\n");
    for (int i = 0; i < CHAR_SET_SIZE; i++) {
        char c = char_set[i];
        int count = count_char(str, c);
        float frequency = get_frequency(str, c);
        printf("%c: %d (%3.2f%%)\n", c, count, frequency * 100);
    }
}

int main() {
    char str[STR_LEN];
    generate_random_string(str);
    printf("Random String: %s\n", str);
    print_statistics(str);
    return 0;
}