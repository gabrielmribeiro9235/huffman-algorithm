#ifndef HUFFMAN_H
#define HUFFMAN_H

typedef struct {
    char character;
    int frequency;
} t_item;

typedef struct {
    char character;
    char *code;
} t_code;

typedef struct _node {
    char character;
    int frequency;
    struct _node *left;
    struct _node *right;
} t_node;

typedef struct {
    t_item items[256];
    int number_of_items;
    t_code codes[256];
    int number_of_codes;
    t_node *root;
    int is_calculated;
} t_huffman;

t_huffman *create_huffman();
void destroy_huffman(t_huffman*);
void add_item(t_huffman*, char, int);
void calculate_huffman(t_huffman*);
void print_huffman(t_huffman*);
void encode(t_huffman*, char*);
void decode(t_huffman*, char*);
void clear_huffman(t_huffman*);

#endif