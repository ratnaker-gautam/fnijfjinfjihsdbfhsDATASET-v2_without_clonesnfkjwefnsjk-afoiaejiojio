//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
void main() {
    char password[100];
    int i, j;
    int score = 0;
    int passwordLength = strlen(password);

    // Check for length
    if (passwordLength >= 8 && passwordLength <= 12) {
        score++;
    }

    // Check for lowercase
    for (i = 0; i < passwordLength; i++) {
        if (islower(password[i])) {
            score++;
            break;
        }
    }

    // Check for uppercase
    for (j = 0; j < passwordLength; j++) {
        if (isupper(password[j])) {
            score++;
            break;
        }
    }

    // Check for numbers
    for (i = 0; i < passwordLength; i++) {
        if (isdigit(password[i])) {
            score++;
            break;
        }
    }

    // Check for special characters
    for (j = 0; j < passwordLength; j++) {
        if (!isalnum(password[j])) {
            score++;
            break;
        }
    }

    // Print the result
    if (score >= 4) {
        printf("Strong Password\n");
    } else {
        printf("Weak Password\n");
    }
}