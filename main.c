
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"huffman/huffman.h"
#define INT_LIMIT 2147483647

int main() {
    printf("------------------------------------------\n");
    printf("Commands:\n");
    printf("add E freq      - Adiciona a frequência de um caracter\n");
    printf("calc            - Calcula os códigos de cada caracter\n");
    printf("print           - Printa os códigos de cada caracter\n");
    printf("cod <string>    - Codifica uma string\n");
    printf("dec <bits>      - Decodifica uma sequência de bits\n");
    printf("clear           - Limpa a tabela de frequências\n");
    printf("exit            - Sai do programa\n");
    printf("------------------------------------------\n");

    t_huffman *huffman = create_huffman();

    if (huffman == NULL) {
        return 1;
    }

    char line[100];

    while (1) {
        printf("->");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        int length = strlen(line);

        while (line[0] == ' ') {
            for (int i = 0; i < length; i++) {
                line[i] = line[i + 1];
            }
        }

        if (strcmp(line, "") == 0) {
            continue;
        }

        char *command = strtok(line, " \t");
        char *parameter = strtok(NULL, "");

        if (parameter != NULL) {
            while (parameter[0] == ' ') {
                parameter++;
            }
        }

        if (strcmp("exit", command) == 0) {
            break;
        }

        if (strcmp("add", command) == 0) {
            char *character = parameter != NULL
                ? strtok(parameter, " \t")
                : NULL;

            char *frequency = strtok(NULL, " \t");

            if (character == NULL || strlen(character) != 1 || frequency == NULL) {
                printf("Invalid command!\n");
                continue;
            }

            char *end;
            long value = strtol(frequency, &end, 10);

            if (*end != '\0' || value <= 0 || value > INT_LIMIT) {
                printf("Invalid frequency!\n");
                continue;
            }

            add_item(huffman, character[0], (int) value);
        } else if (strcmp("calc", command) == 0) {
            calculate_huffman(huffman);
        } else if (strcmp("print", command) == 0) {
            print_huffman(huffman);
        } else if (strcmp("cod", command) == 0) {
            encode(huffman, parameter);
        } else if (strcmp("dec", command) == 0) {
            decode(huffman, parameter);
        } else if (strcmp("clear", command) == 0) {
            clear_huffman(huffman);
        } else {
            printf("Invalid command!\n");
        }
    }

    destroy_huffman(huffman);

    return 0;
}
