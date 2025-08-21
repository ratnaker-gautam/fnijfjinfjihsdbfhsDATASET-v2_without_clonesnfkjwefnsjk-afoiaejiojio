//Falcon2-11B DATASET v1.0 Category: User Input Sanitizer ; Style: dynamic
#include <stdio.h>
#include <ctype.h>

void sanitizeInput(char *input);

int main() {
    char input[100];
    printf("Enter some text: ");
    scanf("%s", input);

    sanitizeInput(input);

    printf("Sanitized Input: %s\n", input);

    return 0;
}

void sanitizeInput(char *input) {
    int i;

    for (i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i])) {
            switch (input[i]) {
                case '&': input[i] = '&amp;'; break;
                case '<': input[i] = '&lt;'; break;
                case '>': input[i] = '&gt;'; break;
                case '"': input[i] = '&quot;'; break;
                case '\'': input[i] = '&#39;'; break;
                case '/': input[i] = '&#x2F;'; break;
                case '`': input[i] = '&#x60;'; break;
                case '=': input[i] = '&#x3D;'; break;
                case '!': input[i] = '&#x21;'; break;
                case '@': input[i] = '&#x40;'; break;
                case '$': input[i] = '&#x24;'; break;
                case '%': input[i] = '&#x25;'; break;
                case '^': input[i] = '&#x5E;'; break;
                case '&amp;': input[i] = '&amp;'; break;
                case '&lt;': input[i] = '&lt;'; break;
                case '&gt;': input[i] = '&gt;'; break;
                case '&quot;': input[i] = '&quot;'; break;
                case '&apos;': input[i] = '&#x27;'; break;
                case '&rsquo;': input[i] = '&#x8220;'; break;
                case '&#x3A;': input[i] = '&#x3A;'; break;
                case '&#x3C;': input[i] = '&#x3C;'; break;
                case '&#x3E;': input[i] = '&#x3E;'; break;
                case '&#x3F;': input[i] = '&#x3F;'; break;
                case '&#x40;': input[i] = '&#x40;'; break;
                case '&#x41;': input[i] = '&#x41;'; break;
                case '&#x42;': input[i] = '&#x42;'; break;
                case '&#x43;': input[i] = '&#x43;'; break;
                case '&#x44;': input[i] = '&#x44;'; break;
                case '&#x45;': input[i] = '&#x45;'; break;
                case '&#x46;': input[i] = '&#x46;'; break;
                case '&#x47;': input[i] = '&#x47;'; break;
                case '&#x48;': input[i] = '&#x48;'; break;
                case '&#x49;': input[i] = '&#x49;'; break;
                case '&#x4A;': input[i] = '&#x4A;'; break;
                case '&#x4B;': input[i] = '&#x4B;'; break;
                case '&#x4C;': input[i] = '&#x4C;'; break;
                case '&#x4D;': input[i] = '&#x4D;'; break;
                case '&#x4E;': input[i] = '&#x4E;'; break;
                case '&#x4F;': input[i] = '&#x4F;'; break;
                case '&#x50;': input[i] = '&#x50;'; break;
                case '&#x51;': input[i] = '&#x51;'; break;
                case '&#x52;': input[i] = '&#x52;'; break;
                case '&#x53;': input[i] = '&#x53;'; break;
                case '&#x54;': input[i] = '&#x54;'; break;
                case '&#x55;': input[i] = '&#x55;'; break;
                case '&#x56;': input[i] = '&#x56;'; break;
                case '&#x57;': input[i] = '&#x57;'; break;
                case '&#x58;': input[i] = '&#x58;'; break;
                case '&#x59;': input[i] = '&#x59;'; break;
                case '&#x5A;': input[i] = '&#x5A;'; break;
                case '&#x5B;': input[i] = '&#x5B;'; break;
                case '&#x5C;': input[i] = '&#x5C;'; break;
                case '&#x5D;': input[i] = '&#x5D;'; break;
                case '&#x5E;': input[i] = '&#x5E;'; break;
                case '&#x5F;': input[i] = '&#x5F;'; break;
                case '&#x60;': input[i] = '&#x60;'; break;
                case '&#x61;': input[i] = '&#x61;'; break;
                case '&#x62;': input[i] = '&#x62;'; break;
                case '&#x63;': input[i] = '&#x63;'; break;
                case '&#x64;': input[i] = '&#x64;'; break;
                case '&#x65;': input[i] = '&#x65;'; break;
                case '&#x66;': input[i] = '&#x66;'; break;
                case '&#x67;': input[i] = '&#x67;'; break;
                case '&#x68;': input[i] = '&#x68;'; break;
                case '&#x69;': input[i] = '&#x69;'; break;
                case '&#x6A;': input[i] = '&#x6A;'; break;
                case '&#x6B;': input[i] = '&#x6B;'; break;
                case '&#x6C;': input[i] = '&#x6C;'; break;
                case '&#x6D;': input[i] = '&#x6D;'; break;
                case '&#x6E;': input[i] = '&#x6E;'; break;
                case '&#x6F;': input[i] = '&#x6F;'; break;
                case '&#x70;': input[i] = '&#x70;'; break;
                case '&#x71;': input[i] = '&#x71;'; break;
                case '&#x72;': input[i] = '&#x72;'; break;
                case '&#x73;': input[i] = '&#x73;'; break;
                case '&#x74;': input[i] = '&#x74;'; break;
                case '&#x75;': input[i] = '&#x75;'; break;
                case '&#x76;': input[i] = '&#x76;'; break;
                case '&#x77;': input[i] = '&#x77;'; break;
                case '&#x78;': input[i] = '&#x78;'; break;
                case '&#x79;': input[i] = '&#x79;'; break;
                case '&#x7A;': input[i] = '&#x7A;'; break;
                case '&#x7B;': input[i] = '&#x7B;'; break;
                case '&#x7C;': input[i] = '&#x7C;'; break;
                case '&#x7D;': input[i] = '&#x7D;'; break;
                case '&#x7E;': input[i] = '&#x7E;'; break;
                case '&#x7F;': input[i] = '&#x7F;'; break;
                default: break;
            }
        }
    }

    printf("Sanitized Input: %s\n", input);

    return 0;
}