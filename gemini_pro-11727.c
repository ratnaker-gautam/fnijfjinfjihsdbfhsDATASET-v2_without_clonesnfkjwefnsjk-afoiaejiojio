//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: post-apocalyptic
// In the desolate wasteland of our post-apocalyptic world,
// let us wield the power of this antivirus scanner.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our arsenal of signatures, honed from the ruins of the old world.
const char* signatures[] = {
    "Virulent.exe",
    "Pestilence.dll",
    "Famine.sys",
    "Desolation.exe",
    "War.bat"
};

int main() {
    // Prepare our scanner for the onslaught.
    printf("Initializing antivirus scanner...\n");

    // Scan the barren landscape of files and directories.
    FILE* file;
    char buffer[1024];
    char* found;

    printf("Scanning the wasteland for remnants of the old world...\n");
    while (1) {
        // Open the next potential threat.
        file = fopen("virus.txt", "r");
        if (file == NULL) break; // Nothing left to scan?

        // Extract the contents of the file.
        while (fgets(buffer, sizeof(buffer), file)) {
            // Search within the file for any string that matches our signatures.
            for (int i = 0; i < sizeof(signatures) / sizeof(char*); i++) {
                found = strstr(buffer, signatures[i]); // Find the signature.
                if (found) {
                    // A virus! Kill it with fire!
                    printf("Virus detected: %s\n", signatures[i]);
                    // TODO: Delete the infected file. (Optional)
                }
            }
        }

        // Close the file.
        fclose(file);
    }

    // The wasteland is safe for now.
    printf("Scanning complete. The wasteland is safe for now.\n");

    // End the program.
    return 0;
}