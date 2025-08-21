//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold a text element
typedef struct {
    char *text;
    int length;
} TextElement;

// Function to create a new TextElement
TextElement* createTextElement(const char *input) {
    TextElement *element = malloc(sizeof(TextElement));
    if (element == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    element->length = strlen(input);
    element->text = malloc((element->length + 1) * sizeof(char));
    if (element->text == NULL) {
        free(element);
        fprintf(stderr, "Memory allocation for text failed!\n");
        exit(EXIT_FAILURE);
    }

    strcpy(element->text, input);
    return element;
}

// Function to compute the Levenshtein distance between two strings
int levenshteinDistance(const char *str1, const char *str2) {
    int lenStr1 = strlen(str1);
    int lenStr2 = strlen(str2);
    
    // Create a distance matrix
    int **distance = malloc((lenStr1 + 1) * sizeof(int *));
    for (int i = 0; i <= lenStr1; i++) {
        distance[i] = malloc((lenStr2 + 1) * sizeof(int));
    }

    // Initialize the distance matrix
    for (int i = 0; i <= lenStr1; i++) {
        distance[i][0] = i; // Deleting all characters from str1
    }
    for (int j = 0; j <= lenStr2; j++) {
        distance[0][j] = j; // Inserting all characters into str1
    }

    // Compute the distance
    for (int i = 1; i <= lenStr1; i++) {
        for (int j = 1; j <= lenStr2; j++) {
            int cost = (str1[i - 1] == str2[j - 1]) ? 0 : 1;
            distance[i][j] = min(min(distance[i - 1][j] + 1,      // Deletion
                                      distance[i][j - 1] + 1),     // Insertion
                                      distance[i - 1][j - 1] + cost); // Substitution
        }
    }

    int result = distance[lenStr1][lenStr2];

    // Free allocated memory
    for (int i = 0; i <= lenStr1; i++) {
        free(distance[i]);
    }
    free(distance);

    return result;
}

// Function to return the smaller of two integers
int min(int a, int b) {
    return (a < b) ? a : b;
}

// Function to transform text to a futuristic format
void futuristicTextConversion(TextElement *element) {
    printf("Converting text to a futuristic format...\n");
    for (int i = 0; i < element->length; i++) {
        char c = element->text[i];
        if (c >= 'a' && c <= 'z') {
            printf("%c", (c - 'a' + 'α')); // Greek alpha representation
        } else if (c >= 'A' && c <= 'Z') {
            printf("%c", (c - 'A' + 'Α')); // Greek Capital Alpha
        } else {
            printf("%c", c); // leave other characters unchanged
        }
    }
    printf("\n");
}

int main() {
    char *input1 = "accuracy";
    char *input2 = "inaccuracy";

    // Create TextElements for the input strings
    TextElement *text1 = createTextElement(input1);
    TextElement *text2 = createTextElement(input2);

    // Calculate Levenshtein Distance
    int distance = levenshteinDistance(text1->text, text2->text);
    printf("The Levenshtein distance between '%s' and '%s' is: %d\n", 
           text1->text, text2->text, distance);

    // Futuristic text conversion demonstration
    futuristicTextConversion(text1);
    futuristicTextConversion(text2);

    // Free allocated memory
    free(text1->text);
    free(text1);
    free(text2->text);
    free(text2);

    return 0;
}