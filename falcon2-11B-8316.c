//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to convert a sentence to pig latin
void convertToPigLatin(char* sentence) {
    // Get the length of the sentence
    int length = strlen(sentence);
    
    // Iterate through each character in the sentence
    for (int i = 0; i < length; i++) {
        // Check if the character is a letter
        if (isalpha(sentence[i])) {
            // Move the vowels to the end of the sentence
            if (sentence[i] == 'a' || sentence[i] == 'e' || sentence[i] == 'i' || sentence[i] == 'o' || sentence[i] == 'u') {
                strcat(sentence, "way");
            }
            // Move the consonants to the end of the sentence
            else {
                int j = i + 1;
                while (j < length &&!isalpha(sentence[j])) {
                    j++;
                }
                char* vowel = &sentence[i];
                while (j < length && isalpha(sentence[j])) {
                    vowel++;
                    j++;
                }
                strcat(sentence, "ay");
                strcat(sentence, &sentence[j]);
            }
        }
        // If the character is not a letter, leave it as is
        else {
            strcat(sentence, &sentence[i]);
        }
    }
    
    // Print the converted sentence
    printf("%s\n", sentence);
}

int main() {
    // Get the sentence from the user
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Convert the sentence to pig latin
    convertToPigLatin(sentence);
    
    return 0;
}