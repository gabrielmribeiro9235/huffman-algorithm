#include<stdlib.h>
#include"huffman.h"

static void destroy_tree(t_node *root) {
    if (root == NULL) {
        return;
    }

    destroy_tree(root->left);
    destroy_tree(root->right);
    free(root);
}

static void destroy_codes(t_code codes[], int number_of_codes) {
    for (int i = 0; i < number_of_codes; i++) {
        free(codes[i].code);
    }
}

static t_node* create_node(char character, int frequency) {
    t_node *node = malloc(sizeof(t_node));
    if (node == NULL) {
        return NULL;
    }

    node->character = character;
    node->frequency = frequency;

    return node;
}

static t_node** create_array_of_nodes(t_huffman *huffman) {
    if (huffman == NULL) {
        return NULL;
    }

    t_node **nodes = malloc(sizeof(t_node*) * huffman->number_of_items);
    if (nodes == NULL) {
        return NULL;
    }
    int number_of_nodes = 0;

    for (int i = 0; i < huffman->number_of_items; i++) {
        nodes[i] = create_node(huffman->items[i].character, huffman->items[i].frequency);
        if (nodes[i] == NULL) {
            free(nodes);
            return NULL;
        }

        number_of_nodes++;
    }

    return nodes;
}

t_huffman *create_huffman() {
    t_huffman *huffman = malloc(sizeof(t_huffman));
    if (huffman == NULL) {
        return NULL;
    }

    huffman->number_of_items = 0;
    huffman->number_of_codes = 0;
    huffman->is_calculated = 0;
    huffman->root = NULL;

    return huffman;
}

void destroy_huffman(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }

    destroy_tree(huffman->root);
    destroy_codes(huffman->codes, huffman->number_of_codes);

    free(huffman);
}

void add_item(t_huffman *huffman, char character, int frequency) {
    if (huffman == NULL || frequency == 0) {
        return;
    }

    for (int i = 0; i < huffman->number_of_items; i++) {
        if (huffman->items[i].character == character) {
            huffman->items[i].frequency = frequency;
            huffman->is_calculated = 0;
            return;
        }
    }

    huffman->items[huffman->number_of_items].character = character;
    huffman->items[huffman->number_of_items].frequency = frequency;
    huffman->number_of_items++;
    huffman->is_calculated = 0;
}

void clear_huffman(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }

    destroy_tree(huffman->root);
    destroy_codes(huffman->codes, huffman->number_of_codes);

    huffman->root = NULL;
    huffman->number_of_codes = 0;
    huffman->number_of_items = 0;
    huffman->is_calculated = 0;
}
