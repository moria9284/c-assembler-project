#ifndef SECOND_PASS_H
#define SECOND_PASS_H
#include "first_pass.h"

void conversion_base_4(unsigned int word, char mor[6]);
char *skip_spaces(char *str);
int instruct_in_binary(char *word, int *opcode);
int addressing_method_type1(char *word, int *errors, int *line_num);
int second_pass(symbol_table *symbols, int *table_count, int* DC, int *data_words, int *sumDataWords, int *ICF,  const char *am_path);

#endif
