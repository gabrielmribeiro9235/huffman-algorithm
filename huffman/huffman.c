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

    for (int i = 0; i < huffman->number_of_codes; i++) {
        free(huffman->codes[i].code);
    }

    free(huffman);
}
