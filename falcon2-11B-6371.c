//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <regex.h>

// Define a regex pattern for matching phone numbers
static const char* PHONE_NUMBER_PATTERN = "(\\d{3})\\s*\\-\\s*(\\d{3})\\s*\\-\\s*(\\d{4})";

// Define a regex pattern for matching email addresses
static const char* EMAIL_ADDRESS_PATTERN = "([a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+)";

// Define a regex pattern for matching URLs
static const char* URL_PATTERN = "((https?|ftp)://[^\\s]+)";

// Function to parse phone numbers from a string
static void parsePhoneNumber(char* input) {
    regex_t phoneNumberRegex;
    regmatch_t phoneNumberMatch[1];

    // Compile the regex pattern
    int rc = regcomp(&phoneNumberRegex, PHONE_NUMBER_PATTERN, REG_EXTENDED);
    if (rc!= 0) {
        fprintf(stderr, "Error compiling regex pattern for phone numbers\n");
        return;
    }

    // Match the regex pattern against the input string
    rc = regexec(&phoneNumberRegex, input, 1, phoneNumberMatch, 0);
    if (rc == 0) {
        printf("Phone number: %s\n", input);
    } else {
        fprintf(stderr, "Error matching regex pattern for phone numbers\n");
    }

    // Clean up the regex object
    regfree(&phoneNumberRegex);
}

// Function to parse email addresses from a string
static void parseEmailAddress(char* input) {
    regex_t emailAddressRegex;
    regmatch_t emailAddressMatch[1];

    // Compile the regex pattern
    int rc = regcomp(&emailAddressRegex, EMAIL_ADDRESS_PATTERN, REG_EXTENDED);
    if (rc!= 0) {
        fprintf(stderr, "Error compiling regex pattern for email addresses\n");
        return;
    }

    // Match the regex pattern against the input string
    rc = regexec(&emailAddressRegex, input, 1, emailAddressMatch, 0);
    if (rc == 0) {
        printf("Email address: %s\n", input);
    } else {
        fprintf(stderr, "Error matching regex pattern for email addresses\n");
    }

    // Clean up the regex object
    regfree(&emailAddressRegex);
}

// Function to parse URLs from a string
static void parseUrl(char* input) {
    regex_t urlRegex;
    regmatch_t urlMatch[1];

    // Compile the regex pattern
    int rc = regcomp(&urlRegex, URL_PATTERN, REG_EXTENDED);
    if (rc!= 0) {
        fprintf(stderr, "Error compiling regex pattern for URLs\n");
        return;
    }

    // Match the regex pattern against the input string
    rc = regexec(&urlRegex, input, 1, urlMatch, 0);
    if (rc == 0) {
        printf("URL: %s\n", input);
    } else {
        fprintf(stderr, "Error matching regex pattern for URLs\n");
    }

    // Clean up the regex object
    regfree(&urlRegex);
}

int main() {
    char input[100];

    // Get input from user
    printf("Enter resume text: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    // Parse phone numbers
    parsePhoneNumber(input);

    // Parse email addresses
    parseEmailAddress(input);

    // Parse URLs
    parseUrl(input);

    return 0;
}