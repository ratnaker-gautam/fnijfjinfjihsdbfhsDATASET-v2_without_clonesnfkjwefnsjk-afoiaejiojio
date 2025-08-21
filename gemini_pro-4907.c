//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: artistic
// A canvas of bytes, a tapestry of light and shade.
// The brushstrokes of art, by sanitization's hand.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// The palette of colors, a symphony of safety.
static char *escape_map[256] = {
    "%00", "%01", "%02", "%03", "%04", "%05", "%06", "%07", // 0 - 7
    "%08", "%09", "%0A", "%0B", "%0C", "%0D", "%0E", "%0F", // 8 - 15
    "%10", "%11", "%12", "%13", "%14", "%15", "%16", "%17", // 16 - 23
    "%18", "%19", "%1A", "%1B", "%1C", "%1D", "%1E", "%1F", // 24 - 31
    "%20", "%21", "%22", "%23", "%24", "%25", "%26", "%27", // 32 - 39
    "%28", "%29", "%2A", "%2B", "%2C", "%2D", "%2E", "%2F", // 40 - 47
    "%30", "%31", "%32", "%33", "%34", "%35", "%36", "%37", // 48 - 55
    "%38", "%39", "%3A", "%3B", "%3C", "%3D", "%3E", "%3F", // 56 - 63
    "%40", "%41", "%42", "%43", "%44", "%45", "%46", "%47", // 64 - 71
    "%48", "%49", "%4A", "%4B", "%4C", "%4D", "%4E", "%4F", // 72 - 79
    "%50", "%51", "%52", "%53", "%54", "%55", "%56", "%57", // 80 - 87
    "%58", "%59", "%5A", "%5B", "%5C", "%5D", "%5E", "%5F", // 88 - 95
    "%60", "%61", "%62", "%63", "%64", "%65", "%66", "%67", // 96 - 103
    "%68", "%69", "%6A", "%6B", "%6C", "%6D", "%6E", "%6F", // 104 - 111
    "%70", "%71", "%72", "%73", "%74", "%75", "%76", "%77", // 112 - 119
    "%78", "%79", "%7A", "%7B", "%7C", "%7D", "%7E", "%7F", // 120 - 127
    "%80", "%81", "%82", "%83", "%84", "%85", "%86", "%87", // 128 - 135
    "%88", "%89", "%8A", "%8B", "%8C", "%8D", "%8E", "%8F", // 136 - 143
    "%90", "%91", "%92", "%93", "%94", "%95", "%96", "%97", // 144 - 151
    "%98", "%99", "%9A", "%9B", "%9C", "%9D", "%9E", "%9F", // 152 - 159
    "%A0", "%A1", "%A2", "%A3", "%A4", "%A5", "%A6", "%A7", // 160 - 167
    "%A8", "%A9", "%AA", "%AB", "%AC", "%AD", "%AE", "%AF", // 168 - 175
    "%B0", "%B1", "%B2", "%B3", "%B4", "%B5", "%B6", "%B7", // 176 - 183
    "%B8", "%B9", "%BA", "%BB", "%BC", "%BD", "%BE", "%BF", // 184 - 191
    "%C0", "%C1", "%C2", "%C3", "%C4", "%C5", "%C6", "%C7", // 192 - 199
    "%C8", "%C9", "%CA", "%CB", "%CC", "%CD", "%CE", "%CF", // 200 - 207
    "%D0", "%D1", "%D2", "%D3", "%D4", "%D5", "%D6", "%D7", // 208 - 215
    "%D8", "%D9", "%DA", "%DB", "%DC", "%DD", "%DE", "%DF", // 216 - 223
    "%E0", "%E1", "%E2", "%E3", "%E4", "%E5", "%E6", "%E7", // 224 - 231
    "%E8", "%E9", "%EA", "%EB", "%EC", "%ED", "%EE", "%EF", // 232 - 239
    "%F0", "%F1", "%F2", "%F3", "%F4", "%F5", "%F6", "%F7", // 240 - 247
    "%F8", "%F9", "%FA", "%FB", "%FC", "%FD", "%FE", "%FF"  // 248 - 255
};

// The canvas, where the art takes shape.
char *sanitize_url(const char *url) {
    // A brush dipped in safety's hue.
    char *sanitized = (char *)malloc(3 * strlen(url) + 1);
    if (!sanitized) return NULL;

    // Stroke by stroke, we paint the URL.
    char *ptr = sanitized;
    while (*url) {
        if (*url < 256 && escape_map[*url]) {
            strcpy(ptr, escape_map[*url]);
            ptr += strlen(escape_map[*url]);
        } else {
            *ptr++ = *url;
        }
        url++;
    }
    *ptr = '\0';

    // The masterpiece complete, ready to adorn the world.
    return sanitized;
}

int main() {
    // A sample URL, awaiting its transformation.
    char *url = "https://example.com/path/to/file?query=string#fragment";

    // The magic of sanitization, transforming the URL.
    char *sanitized = sanitize_url(url);

    // Displaying the sanitized URL, a symphony of safety.
    printf("Sanitized URL: %s\n", sanitized);

    // Freeing the canvas, the art complete.
    free(sanitized);

    return 0;
}