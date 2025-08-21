//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: imaginative
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct gnome {
    char name[5];
    int age;
    char wisdom[MAX_LENGTH];
} Gnome;

void gnome_greeting(Gnome* gnome) {
    printf("\nHello traveler! I am Gnomo, the wise gnome of the forest.\n");
    printf("I shall help you with your string manipulation needs.\n");
}

void reverse_string(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

void gnome_reverse_string(char* str, Gnome* gnome) {
    reverse_string(str);
    printf("\n%s has been reversed!\n", str);
    sprintf(gnome->wisdom, "%s has gained new insights by reversing %s.\n", gnome->name, str);
}

void gnome_concatenate_strings(char* str1, char* str2, Gnome* gnome) {
    char concatenated_string[MAX_LENGTH];
    strcat(concatenated_string, str1);
    strcat(concatenated_string, str2);
    printf("\n%s and %s have been concatenated into %s.\n", str1, str2, concatenated_string);
    sprintf(gnome->wisdom, "%s has gained wisdom by combining %s and %s into %s.\n", gnome->name, str1, str2, concatenated_string);
}

void gnome_find_length(char* str, Gnome* gnome) {
    int length = strlen(str);
    printf("\n%s has %d characters.\n", str, length);
    sprintf(gnome->wisdom, "%s has gained new knowledge about the length of %s, which is %d characters long.\n", gnome->name, str, length);
}

void gnome_print_wisdom(Gnome* gnome) {
    printf("\n%s: %s\n", gnome->name, gnome->wisdom);
}

int main() {
    Gnome gnome = {"Gnomo", 500, ""};
    char str1[MAX_LENGTH] = "Hello, World!";
    char str2[MAX_LENGTH] = "Gnome's Forest";

    gnome_greeting(&gnome);

    gnome_reverse_string(str1, &gnome);

    gnome_concatenate_strings(str1, str2, &gnome);

    gnome_find_length(str1, &gnome);

    gnome_print_wisdom(&gnome);

    return 0;
}