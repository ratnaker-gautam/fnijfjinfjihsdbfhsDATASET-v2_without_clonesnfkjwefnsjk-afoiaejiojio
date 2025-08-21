//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOK_ERR -1
#define TOK_EOF 0
#define TOK_LBRACE 1
#define TOK_RBRACE 2
#define TOK_LBRACKET 3
#define TOK_RBRACKET 4
#define TOK_COMMA 5
#define TOK_COLON 6
#define TOK_STRING 7
#define TOK_NUMBER 8
#define TOK_TRUE 9
#define TOK_FALSE 10
#define TOK_NULL 11

struct token {
	int type;
	char *value;
};

struct json_parser {
	char *input;
	char *pos;
	struct token token;
};

void json_parser_init(struct json_parser *parser, char *input) {
	parser->input = input;
	parser->pos = input;
	parser->token.type = TOK_ERR;
}

void json_parser_free(struct json_parser *parser) {
	if (parser->token.value != NULL) {
		free(parser->token.value);
	}
}

int json_parser_next_token(struct json_parser *parser) {
	parser->token.type = TOK_ERR;
	parser->token.value = NULL;

	while (*parser->pos != '\0' && isspace((unsigned char)*parser->pos)) {
		parser->pos++;
	}

	if (*parser->pos == '\0') {
		parser->token.type = TOK_EOF;
		return 0;
	}

	switch (*parser->pos) {
	case '{':
		parser->token.type = TOK_LBRACE;
		parser->pos++;
		break;
	case '}':
		parser->token.type = TOK_RBRACE;
		parser->pos++;
		break;
	case '[':
		parser->token.type = TOK_LBRACKET;
		parser->pos++;
		break;
	case ']':
		parser->token.type = TOK_RBRACKET;
		parser->pos++;
		break;
	case ',':
		parser->token.type = TOK_COMMA;
		parser->pos++;
		break;
	case ':':
		parser->token.type = TOK_COLON;
		parser->pos++;
		break;
	case '"':
		parser->token.type = TOK_STRING;
		parser->pos++;
		while (*parser->pos != '"' && *parser->pos != '\0') {
			parser->pos++;
		}
		if (*parser->pos == '"') {
			parser->token.value = malloc(parser->pos - parser->token.value + 1);
			memcpy(parser->token.value, parser->token.value, parser->pos - parser->token.value);
			parser->token.value[parser->pos - parser->token.value] = '\0';
			parser->pos++;
		}
		break;
	case '-':
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		parser->token.type = TOK_NUMBER;
		while (isdigit((unsigned char)*parser->pos) || *parser->pos == '.' || *parser->pos == 'e' || *parser->pos == 'E') {
			parser->pos++;
		}
		parser->token.value = malloc(parser->pos - parser->token.value + 1);
		memcpy(parser->token.value, parser->token.value, parser->pos - parser->token.value);
		parser->token.value[parser->pos - parser->token.value] = '\0';
		break;
	case 't':
		if (strncmp(parser->pos, "true", 4) == 0) {
			parser->token.type = TOK_TRUE;
			parser->pos += 4;
		}
		break;
	case 'f':
		if (strncmp(parser->pos, "false", 5) == 0) {
			parser->token.type = TOK_FALSE;
			parser->pos += 5;
		}
		break;
	case 'n':
		if (strncmp(parser->pos, "null", 4) == 0) {
			parser->token.type = TOK_NULL;
			parser->pos += 4;
		}
		break;
	default:
		parser->token.type = TOK_ERR;
		break;
	}

	return 0;
}

void print_usage() {
	printf("Usage: json_parser <input>\n");
	printf("Example: json_parser \"{\\\"name\\\":\\\"John Doe\\\",\\\"age\\\":30}\"\n");
}

int main(int argc, char **argv) {
	if (argc != 2) {
		print_usage();
		return 1;
	}

	struct json_parser parser;
	json_parser_init(&parser, argv[1]);

	while (json_parser_next_token(&parser) == 0) {
		switch (parser.token.type) {
		case TOK_LBRACE:
			printf("{");
			break;
		case TOK_RBRACE:
			printf("}");
			break;
		case TOK_LBRACKET:
			printf("[");
			break;
		case TOK_RBRACKET:
			printf("]");
			break;
		case TOK_COMMA:
			printf(", ");
			break;
		case TOK_COLON:
			printf(": ");
			break;
		case TOK_STRING:
			printf("\"%s\"", parser.token.value);
			break;
		case TOK_NUMBER:
			printf("%s", parser.token.value);
			break;
		case TOK_TRUE:
			printf("true");
			break;
		case TOK_FALSE:
			printf("false");
			break;
		case TOK_NULL:
			printf("null");
			break;
		case TOK_EOF:
			printf("\n");
			break;
		default:
			printf("Error parsing JSON input\n");
			return 1;
		}
	}

	json_parser_free(&parser);
	return 0;
}