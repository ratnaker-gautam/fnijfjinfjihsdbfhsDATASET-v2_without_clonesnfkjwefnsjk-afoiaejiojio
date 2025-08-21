//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SAFE_STRLEN 2048

//Sanitizes a URL by removing dangerous characters
char* sanitize_url(const char *url) {
	char *safe_url = malloc(SAFE_STRLEN);
	if (!safe_url) {
		return NULL;
	}

	int safe_url_len = 0;
	for (const char *p = url; *p && safe_url_len < SAFE_STRLEN - 1; ++p) {
		if (isalnum(*p) || *p == '.' || *p == '-' || *p == '_' || *p == '%') {
			safe_url[safe_url_len++] = *p;
		} else {
			safe_url[safe_url_len++] = '%';
			sprintf(safe_url + safe_url_len, "%02X", (unsigned char)*p);
			safe_url_len += 2;
		}
	}
	safe_url[safe_url_len] = '\0';

	return safe_url;
}

//Prints the sanitized URL
void print_safe_url(const char *url) {
	char *safe_url = sanitize_url(url);
	if (!safe_url) {
		printf("Error: Could not sanitize URL '%s'\n", url);
		return;
	}

	printf("Sanitized URL: %s\n", safe_url);
	free(safe_url);
}

int main() {
	print_safe_url("https://example.com/path/to/file.html?query=string");
	print_safe_url("https://example.com/path/to/file.html?query=string&param=value");
	print_safe_url("https://example.com/path/to/file.html?query=string#fragment");
	print_safe_url("https://example.com/path/to/file.html?query=string&param=value#fragment");
	print_safe_url("https://example.com/path/to/file.html?query=string%20with%20spaces");
	print_safe_url("https://example.com/path/to/file.html?query=string%20with%20spaces&param=value%20with%20spaces");
	print_safe_url("https://example.com/path/to/file.html?query=string%20with%20spaces#fragment%20with%20spaces");
	print_safe_url("https://example.com/path/to/file.html?query=string%20with%20spaces&param=value%20with%20spaces#fragment%20with%20spaces");

	printf("Sanitizing URLs with dangerous characters:\n");
	print_safe_url("https://example.com/path/to/file.html?query=<script>alert('XSS');</script>");
	print_safe_url("https://example.com/path/to/file.html?query=<iframe src=\"https://evil.com/phishing\"></iframe>");
	print_safe_url("https://example.com/path/to/file.html?query=<svg/onload=alert('XSS')>");
	print_safe_url("https://example.com/path/to/file.html?query=<body/onload=alert('XSS')>");

	return 0;
}