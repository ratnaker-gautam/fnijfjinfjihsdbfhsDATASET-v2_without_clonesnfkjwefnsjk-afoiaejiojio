//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAFE_STRCPY(dest, src) strncpy(dest, src, sizeof(dest) - 1)

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // 1. String Concatenation

    char str1[] = "Hello";
    char str2[] = "World";
    char str3[100];

    SAFE_STRCPY(str3, str1);
    strcat(str3, ", ");
    strcat(str3, str2);
    printf("%s\n", str3); // Output: Hello, World

    // 2. String Comparison

    int result = strcmp(str1, str2);
    if (result < 0) {
        printf("%s is less than %s\n", str1, str2);
    } else if (result > 0) {
        printf("%s is greater than %s\n", str1, str2);
    } else {
        printf("%s is equal to %s\n", str1, str2);
    } // Output: Hello is less than World

    // 3. String Tokenization

    char str4[] = "This is a sample string";
    char *tokens[10];
    int num_tokens = 0;

    char *token = strtok(str4, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i + 1, tokens[i]);
    }
    // Output:
    // Token 1: This
    // Token 2: is
    // Token 3: a
    // Token 4: sample
    // Token 5: string

    // 4. String Manipulation with Pointers

    char str5[] = "Example";
    char *ptr = str5;

    while (*ptr != '\0') {
        *ptr = toupper(*ptr);
        ptr++;
    }

    printf("Uppercase string: %s\n", str5); // Output: EXAMPLE

    // 5. String Length

    int len = strlen(str5);
    printf("Length of string: %d\n", len); // Output: 7

    // 6. String Copy (Using memcpy)

    char str6[] = "Original";
    char str7[100];

    memcpy(str7, str6, sizeof(str6));
    printf("Copied string: %s\n", str7); // Output: Original

    // 7. String Reversal

    char str8[] = "Reverse";
    int len8 = strlen(str8);

    for (int i = 0; i < len8 / 2; i++) {
        char temp = str8[i];
        str8[i] = str8[len8 - i - 1];
        str8[len8 - i - 1] = temp;
    }

    printf("Reversed string: %s\n", str8); // Output: esreveR

    // 8. Integer to String Conversion

    int num = 12345;
    char str9[100];

    sprintf(str9, "%d", num);
    printf("Integer converted to string: %s\n", str9); // Output: 12345

    // 9. String to Integer Conversion

    char str10[] = "67890";
    int converted_num;

    sscanf(str10, "%d", &converted_num);
    printf("String converted to integer: %d\n", converted_num); // Output: 67890

    // 10. Dynamic String Allocation

    char *str11 = malloc(100);
    strcpy(str11, "Dynamically allocated string");

    printf("Dynamic string: %s\n", str11); // Output: Dynamically allocated string

    free(str11);

    return 0;
}