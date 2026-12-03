#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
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

static void clear_calculation(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }

    destroy_tree(huffman->root);
    destroy_codes(huffman->codes, huffman->number_of_codes);

    huffman->root = NULL;
    huffman->number_of_codes = 0;
    huffman->is_calculated = 0;
}

static t_node* create_node(char character, int frequency) {
    t_node *node = malloc(sizeof(t_node));
    if (node == NULL) {
        return NULL;
    }

    node->character = character;
    node->frequency = frequency;
    node->left = NULL;
    node->right = NULL;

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
            for (int j = 0; j < i; j++) {
                free(nodes[j]);
            }

            free(nodes);
            return NULL;
        }

        number_of_nodes++;
    }

    return nodes;
}

static void remove_node(t_node **nodes, int index_to_remove, int number_of_nodes) {
    for (int i = index_to_remove; i < number_of_nodes - 1; i++) {
        nodes[i] = nodes[i+1];
    }
}

static t_node* build_tree(t_node **nodes, int number_of_nodes) {
    if (number_of_nodes == 0) {
        return NULL;
    }

    while (number_of_nodes > 1) {
        int min_index1 = -1;
        int min_index2 = -1;

        for (int i = 0; i < number_of_nodes; i++) {
            if (min_index1 == -1 || nodes[i]->frequency < nodes[min_index1]->frequency) {
                min_index2 = min_index1;
                min_index1 = i;
            } else if (min_index2 == -1 || nodes[i]->frequency < nodes[min_index2]->frequency) {
                min_index2 = i;
            }
        }

        t_node *min_node1 = nodes[min_index1];
        t_node *min_node2 = nodes[min_index2];

        if (min_index1 > min_index2) {
            int temp = min_index1;
            min_index1 = min_index2;
            min_index2 = temp;
        }

        remove_node(nodes, min_index2, number_of_nodes);
        number_of_nodes--;

        remove_node(nodes, min_index1, number_of_nodes);
        number_of_nodes--;

        t_node *new = create_node('\0', min_node1->frequency + min_node2->frequency);
        if (new == NULL) {
            destroy_tree(min_node1);
            destroy_tree(min_node2);

            for (int i = 0; i < number_of_nodes; i++) {
                destroy_tree(nodes[i]);
            }

            return NULL;
        }

        new->left = min_node1;
        new->right = min_node2;

        nodes[number_of_nodes++] = new;
    }

    return nodes[0];
}

static char* build_code(char c, t_node *node) {
    if (node == NULL) {
        return NULL;
    }

    if (node->left == NULL && node->right == NULL && node->character == c) {
        char *code = malloc(1);

        if (code == NULL) {
            return NULL;
        }

        code[0] = '\0';
        return code;
    }

    char *left = build_code(c, node->left);

    if (left != NULL) {
        char *init = malloc(sizeof(char) * (strlen(left) + 2));
        if (init == NULL) {
            free(left);
            return NULL;
        }

        init[0] = '0';
        init[1] = '\0';

        char *code = strcat(init, left);

        free(left);

        return code;
    }

    char *right = build_code(c, node->right);
    if (right != NULL) {
        char *init = malloc(sizeof(char) * (strlen(right) + 2));
        if (init == NULL) {
            free(right);
            return NULL;
        }

        init[0] = '1';
        init[1] = '\0';

        char *code = strcat(init, right);

        free(right);

        return code;
    }

    return NULL;
}

static void build_codes(t_huffman *huffman) {
    if (huffman == NULL || huffman->root == NULL) {
        return;
    }

    for (int i = 0; i < huffman->number_of_items; i++) {
        char c = huffman->items[i].character;

        huffman->codes[huffman->number_of_codes].character = c;

        if (huffman->root->left == NULL && huffman->root->right == NULL) {
            huffman->codes[huffman->number_of_codes].code = malloc(2);

            if (huffman->codes[huffman->number_of_codes].code != NULL) {
                strcpy(huffman->codes[huffman->number_of_codes].code, "0");
            }
        } else {
            huffman->codes[huffman->number_of_codes].code = build_code(c, huffman->root);
        }

        if (huffman->codes[huffman->number_of_codes].code == NULL) {
            destroy_codes(huffman->codes, huffman->number_of_codes);
            huffman->number_of_codes = 0;
            return;
        }

        huffman->number_of_codes++;
    }

    huffman->is_calculated = 1;
}

static int count_characters(char *string) {
    if (string == NULL) {
        return 0;
    }

    int result = 0;
    int len = strlen(string);

    for (int i = 0; i < len; i++) {
        int already_counted = 0;

        for (int j = 0; j < i; j++) {
            if (string[i] == string[j]) {
                already_counted = 1;
                break;
            }
        }

        if (already_counted == 0) {
            result++;
        }
    }

    return result;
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
    if (huffman == NULL || frequency <= 0) {
        return;
    }

    clear_calculation(huffman);

    for (int i = 0; i < huffman->number_of_items; i++) {
        if (huffman->items[i].character == character) {
            huffman->items[i].frequency = frequency;
            return;
        }
    }

    huffman->items[huffman->number_of_items].character = character;
    huffman->items[huffman->number_of_items].frequency = frequency;
    huffman->number_of_items++;
}

void calculate_huffman(t_huffman *huffman) {
    if (huffman == NULL) {
        return;
    }

    clear_calculation(huffman);

    if (huffman->number_of_items == 0) {
        return;
    }

    t_node **nodes = create_array_of_nodes(huffman);

    if (nodes == NULL) {
        return;
    }

    huffman->root = build_tree(nodes, huffman->number_of_items);

    free(nodes);

    if (huffman->root == NULL) {
        return;
    }

    build_codes(huffman);
}

void print_huffman(t_huffman *huffman) {
    if (huffman == NULL || huffman->is_calculated == 0) {
        return;
    }

    for (int i = 0; i < huffman->number_of_codes; i++) {
        t_code current_code = huffman->codes[i];
        int frequency = 0;

        for (int j = 0; j < huffman->number_of_items; j++) {
            if (huffman->items[j].character == current_code.character) {
                frequency = huffman->items[j].frequency;
                break;
            }
        }

        printf("%c com frequencia %d codificado como %s\n", current_code.character, frequency, current_code.code);
    }
}

void encode(t_huffman *huffman, char *input) {
    if (huffman == NULL || huffman->is_calculated == 0 || input == NULL || strlen(input) == 0) {
        return;
    }

    int input_size = strlen(input);
    int max_code_size = 0;

    for (int i = 0; i < huffman->number_of_codes; i++) {
        int code_size = strlen(huffman->codes[i].code);

        if (code_size > max_code_size) {
            max_code_size = code_size;
        }
    }

    char output[input_size * max_code_size + 1];

    output[0] = '\0';

    for (int i = 0; i < input_size; i++) {
        int exists = 0;
        for (int j = 0; j < huffman->number_of_codes; j++) {
            if (input[i] == huffman->codes[j].character) {
                strcat(output, huffman->codes[j].code);
                exists = 1;
                break;
            }
        }
        if (!exists) {
            printf("%c não foi adicionado a tabela de frequências\n", input[i]);
            return;
        }
    }

    int output_size = strlen(output);
    int distinct_characters = count_characters(input);
    int min_bits_per_character = ceil(log2(distinct_characters));

    if (min_bits_per_character == 0) {
        min_bits_per_character = 1;
    }

    int min_bits = min_bits_per_character * input_size;
    int size_with_eight_bits = input_size * 8;

    printf("%s %.2f%% %.2f%%\n", output, 100 * output_size / (double) size_with_eight_bits, 100 * output_size / (double) min_bits);
}

void decode(t_huffman *huffman, char *input) {
    if (huffman == NULL || huffman->is_calculated == 0 || input == NULL || strlen(input) == 0) {
        return;
    }

    int input_size = strlen(input);

    char output[input_size + 1];
    char substring[input_size + 1];

    output[0] = '\0';
    substring[0] = '\0';
    int substring_size = 0;

    for (int i = 0; i < input_size; i++) {
        if (input[i] != '0' && input[i] != '1') {
            printf("Código inválido\n");
            return;
        }

        substring[substring_size++] = input[i];
        substring[substring_size] = '\0';

        for (int j = 0; j < huffman->number_of_codes; j++) {
            if (strcmp(huffman->codes[j].code, substring) == 0) {
                char temp[2] = {huffman->codes[j].character, '\0'};
                strcat(output, temp);

                substring_size = 0;
                substring[0] = '\0';

                break;
            }
        }
    }

    if (substring_size > 0) {
        printf("Código inválido\n");
        return;
    }

    printf("%s\n", output);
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
