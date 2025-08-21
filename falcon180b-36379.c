//Falcon-180B DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char input[1000];
    char* token;
    char* delim = ",.?!;:\"'";
    int count = 0;
    int word_count = 0;
    int sentence_count = 0;
    int paragraph_count = 0;

    // Post-apocalyptic message
    printf("In the aftermath of the Great Collapse, humanity struggles to survive.\n");
    printf("The once-great cities lie in ruins, their towering skyscrapers now nothing more than crumbling\n");
    printf("monuments to a bygone era.\n");
    printf("The few remaining survivors band together in small communities, eking out a meager existence\n");
    printf("amidst the desolation and despair.\n");
    printf("Life is harsh and unforgiving, and death lurks around every corner.\n");
    printf("But still, we persevere, clinging to the hope that one day, we will rebuild what was lost.\n");

    // Get user input
    printf("\nEnter your message: ");
    fgets(input, sizeof(input), stdin);

    // Process input
    token = strtok(input, delim);
    while (token!= NULL) {
        if (strlen(token) > 0) {
            word_count++;
        }
        if (token[strlen(token) - 1] == '.' || token[strlen(token) - 1] == '?' || token[strlen(token) - 1] == '!') {
            sentence_count++;
        }
        if (token[strlen(token) - 1] == '.' && paragraph_count == 0) {
            paragraph_count++;
        }
        count++;
        token = strtok(NULL, delim);
    }

    // Output results
    printf("\nYour message contains:\n");
    printf("- %d words\n", word_count);
    printf("- %d sentences\n", sentence_count);
    printf("- %d paragraphs\n", paragraph_count);

    return 0;
}