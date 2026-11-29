#include<stdlib.h>
#include"huffman.h"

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