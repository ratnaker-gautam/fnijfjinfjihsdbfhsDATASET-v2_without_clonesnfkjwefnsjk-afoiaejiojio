//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 16
#define MIN_PASSWORD_LENGTH 8
#define CHAR_SETS 4

void present_circle_of_characters() {
    printf("In the realm of Verona fair,\n");
    printf("Where lovers meet and hearts do dare,\n\n");
    printf("We seek a password strong and true,\n");
    printf("For love's embrace, and safety too.\n");
    printf("Each character, a fate entwined,\n");
    printf("In secrecy and strength combined.\n\n");
}

void provide_password_description() {
    printf("Each password shall be born from:\n");
    printf("1. Uppercase letters (A-Z)\n");
    printf("2. Lowercase letters (a-z)\n");
    printf("3. Special characters (!@#$%^&*)\n");
    printf("4. Digits (0-9)\n\n");
    printf("So raise thy quill, let love take flight,\n");
    printf("For in this script, we craft with might.\n");
}

char generate_random_character(char char_set) {
    int rand_index;
    switch (char_set) {
        case 'U': // Uppercase
            rand_index = rand() % 26; 
            return 'A' + rand_index;
        case 'L': // Lowercase
            rand_index = rand() % 26; 
            return 'a' + rand_index;
        case 'D': // Digit
            rand_index = rand() % 10; 
            return '0' + rand_index;
        case 'S': // Special
            char specials[] = "!@#$%^&*"; 
            rand_index = rand() % strlen(specials);
            return specials[rand_index];
        default:
            return '\0';
    }
}

void create_password(char *password) {
    int length = MIN_PASSWORD_LENGTH + rand() % (MAX_PASSWORD_LENGTH - MIN_PASSWORD_LENGTH + 1);
    int type_count[CHAR_SETS] = {0}; // Upper, Lower, Digits, Special

    // Ensure at least one character from each character set is included
    password[0] = generate_random_character('U'); type_count[0]++;
    password[1] = generate_random_character('L'); type_count[1]++;
    password[2] = generate_random_character('D'); type_count[2]++;
    password[3] = generate_random_character('S'); type_count[3]++;
    
    for (int i = 4; i < length; i++) {
        char char_set = "ULDS"[rand() % CHAR_SETS];
        password[i] = generate_random_character(char_set);
    }

    // Shuffle the password to ensure randomness
    for (int i = 0; i < length; i++) {
        int random_index = rand() % length;
        char temp = password[i];
        password[i] = password[random_index];
        password[random_index] = temp;
    }
    
    password[length] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL));
    present_circle_of_characters();
    provide_password_description();

    char password[MAX_PASSWORD_LENGTH + 1];
    create_password(password);
    
    printf("\nBehold, a password from our love-struck pen:\n");
    printf("Your secret shall remain safe, again and again:\n");
    printf("-> %s <-\n\n", password);
    printf("Cherish it well, like Juliet's love,\n");
    printf("A strong shield, blessed from above.\n");

    return 0;
}