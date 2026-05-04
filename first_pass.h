#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#define MAX_SYMBOL 100
typedef struct {
	char name[30];
	int address;
	char type[30];
    int is_entry;
}symbol_table;

int structs(char* word);
char* skip_spaces(char* str);
int label_check(char *line, symbol_table *symbols, int *IC, int *DC, int *table_count, int *errors, int *line_num);
int check_SDM(int *DC, char *line, int *data_words, int *data_word_place, int *sumDataWords, int *errors, int *line_num);
int check_extern(symbol_table *symbols, int *table_count, char *line, int *errors, int *line_num);
int addressing_method_type(char *word, int *errors, int *line_num);
int check_instruction_mode1(char *temp_instruct, int *IC, int *op2, int *errors, int *line_num);
int check_instruction_mode2(char *temp_instruct, int *IC, int *op1, int *op2, int *errors, int *line_num);
int check_num_of_operand(char* word) ;

int check_num_of_word1(int* op2, int* IC);

int check_num_of_word2(int* op1, int* op2, int* IC);
int check_instructions(int *IC, char *line, int *errors, int *line_num);
void fill_struct();
int first_pass(symbol_table *symbols, int *IC, int *DC, int *table_count, int *data_words, int *sumDataWords, int *ICF,const char *am_path);

#endif
