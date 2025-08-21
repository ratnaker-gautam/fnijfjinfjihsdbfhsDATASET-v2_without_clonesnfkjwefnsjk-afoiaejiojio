//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct node {
	char *name;
	char *value;
	struct node *parent;
	struct node *next;
	struct node *children;
} node;

node *create_node(char *name, char *value, node *parent) {
	node *new_node = malloc(sizeof(node));
	new_node->name = strdup(name);
	new_node->value = strdup(value);
	new_node->parent = parent;
	new_node->next = NULL;
	new_node->children = NULL;
	return new_node;
}

void free_node(node *node) {
	free(node->name);
	free(node->value);
	free(node);
}

void free_tree(node *root) {
	if (root == NULL) {
		return;
	}

	node *current = root;
	while (current != NULL) {
		node *next = current->next;
		free_tree(current->children);
		free_node(current);
		current = next;
	}
}

node *parse_xml(char *xml) {
	size_t xml_length = strlen(xml);

	// Initialize the stack.
	node *stack[xml_length];
	int stack_top = 0;

	// Initialize the root node.
	node *root = NULL;

	// Parse the XML.
	for (size_t i = 0; i < xml_length; i++) {
		char c = xml[i];

		// Start of a new tag.
		if (c == '<') {
			// Find the end of the tag name.
			size_t end_of_tag = strcspn(xml + i + 1, " />");

			// Create a new node.
			char *tag_name = strndup(xml + i + 1, end_of_tag);
			node *new_node = create_node(tag_name, NULL, stack[stack_top - 1]);

			// Push the new node onto the stack.
			stack[stack_top++] = new_node;

			// If the new node is the root node, set the root node to the new node.
			if (root == NULL) {
				root = new_node;
			}

			// Find the end of the tag.
			i += end_of_tag + 1;
		}

		// End of a tag.
		else if (c == '>') {
			// Pop the top node from the stack.
			stack_top--;
		}

		// Text content.
		else if (c != ' ' && c != '\n' && c != '\t') {
			// Find the end of the text content.
			size_t end_of_text = strcspn(xml + i, "<");

			// Create a new node.
			char *text_content = strndup(xml + i, end_of_text);
			node *new_node = create_node(NULL, text_content, stack[stack_top - 1]);

			// Append the new node to the current node.
			if (stack[stack_top - 1]->children == NULL) {
				stack[stack_top - 1]->children = new_node;
			} else {
				node *current = stack[stack_top - 1]->children;
				while (current->next != NULL) {
					current = current->next;
				}
				current->next = new_node;
			}

			// Find the end of the text content.
			i += end_of_text;
		}
	}

	// Return the root node.
	return root;
}

int main() {
	// Parse the XML.
	char *xml = "<root><child1>value1</child1><child2>value2</child2></root>";
	node *root = parse_xml(xml);

	// Print the XML tree.
	node *current = root;
	while (current != NULL) {
		printf("%s: %s\n", current->name, current->value);
		current = current->next;
	}

	// Free the XML tree.
	free_tree(root);

	return 0;
}