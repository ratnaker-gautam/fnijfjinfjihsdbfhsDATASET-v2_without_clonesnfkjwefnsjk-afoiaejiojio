//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 256

// Function to generate a poetic line for each letter
void generatePoeticLine(char letter, char *line) {
    // Create a basic poetic structure for demonstration
    switch(tolower(letter)) {
        case 'a':
            strcpy(line, "Astonishing dreams await in the night.");
            break;
        case 'b':
            strcpy(line, "Beneath the stars, our stories ignite.");
            break;
        case 'c':
            strcpy(line, "Countless wishes whisper in the breeze.");
            break;
        case 'd':
            strcpy(line, "Dancing shadows lead us to tranquil seas.");
            break;
        case 'e':
            strcpy(line, "Endless horizons, where the skies embrace.");
            break;
        case 'f':
            strcpy(line, "Forever echoing the songs of grace.");
            break;
        case 'g':
            strcpy(line, "Glistening rivers flowing through our dreams.");
            break;
        case 'h':
            strcpy(line, "Hope transcends, or so it seems.");
            break;
        case 'i':
            strcpy(line, "Inspiring hearts with the promise of light.");
            break;
        case 'j':
            strcpy(line, "Journeys begin with faith taking flight.");
            break;
        case 'k':
            strcpy(line, "Kaleidoscope visions bursting in mind.");
            break;
        case 'l':
            strcpy(line, "Love's gentle touch is the rarest find.");
            break;
        case 'm':
            strcpy(line, "Moonlit whispers linger in the air.");
            break;
        case 'n':
            strcpy(line, "Nature's symphony sings with flair.");
            break;
        case 'o':
            strcpy(line, "Oceans of dreams come crashing ashore.");
            break;
        case 'p':
            strcpy(line, "Promises written on the sands of yore.");
            break;
        case 'q':
            strcpy(line, "Quiet moments grant the heart's sweet song.");
            break;
        case 'r':
            strcpy(line, "Radiant paths where we all belong.");
            break;
        case 's':
            strcpy(line, "Starlit nights are where wishes start.");
            break;
        case 't':
            strcpy(line, "Time weaves tales that touch every heart.");
            break;
        case 'u':
            strcpy(line, "Unfolding destinies, beautiful and rare.");
            break;
        case 'v':
            strcpy(line, "Vast wonders await those who dare.");
            break;
        case 'w':
            strcpy(line, "Whispers of love fill the starlit scene.");
            break;
        case 'x':
            strcpy(line, "Xylophones play a melody serene.");
            break;
        case 'y':
            strcpy(line, "Yearning for moments that life won't conceal.");
            break;
        case 'z':
            strcpy(line, "Zephyrs dance lightly, a dream to reveal.");
            break;
        default:
            strcpy(line, "");
            break;
    }
}

// Main function
int main() {
    char word[MAX_WORD_LENGTH];
    char line[MAX_LINE_LENGTH];

    printf("Welcome to the Acrostic Poetry Generator!\n");
    printf("Please enter a word (up to 100 characters): ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    // Remove the newline character from the input if present
    size_t length = strlen(word);
    if (length > 0 && word[length - 1] == '\n') {
        word[length - 1] = '\0';
    }

    // Ensure the word is composed of valid characters only
    for (size_t i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            printf("Please enter a valid word containing only alphabets.\n");
            return 1;
        }
    }

    // Generate and display the poetic lines
    printf("\nHere is your acrostic poetry:\n");
    for (size_t i = 0; i < strlen(word); i++) {
        char current_letter = word[i];
        generatePoeticLine(current_letter, line);
        printf("%c: %s\n", current_letter, line);
    }

    printf("\nThank you for creating poetry with us! Until next time...\n");
    return 0;
}