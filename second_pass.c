#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "first_pass.h"

void conversion_base_4(unsigned int word, char mor[6])
{                                   /* This function takes a binary word and converts it to base four. */
    unsigned int v = word & 0x3FFu; /* keep only the ten bits of the word. */
    int i;
    for (i = 0; i < 5; i++)
    {
        int shift = (4 - i) * 2;
        unsigned int digit = (v >> shift) & 0x3u; /* Move right to the end of the word and give me the two bits. */
        if (digit == 0)
        { /* 00 = a */
            mor[i] = 'a';
        }
        else if (digit == 1)
        { /* 01 = b */
            mor[i] = 'b';
        }
        else if (digit == 2)
        { /* 10 = c */
            mor[i] = 'c';
        }
        else if (digit == 3)
        { /* 11 = d */
            mor[i] = 'd';
        }
    }
    mor[5] = '\0';
}

int addressing_method_type1(char *word, int *errors, int *line_num)
{ /* This function checks each case and matches it with the appropriate addressing method. */
    int degel_matrix = 0;
    char *first_bracket = NULL;
    char *second_bracket = NULL;
    char *third_bracket = NULL;
    char *fourth_bracket = NULL;
    int addressing_method = 0;
    if (word[0] == '#')
    { /* Immediate address */
        char *p = word + 1;
        if (*p == '+' || *p == '-')
        {
            p++;
        }
        if (!isdigit((unsigned char)*p))
        {
            printf("error. there is not a number after the #. line: %d\n", *line_num);
            (*errors)++;
            return -1;
        }
        while (isdigit((unsigned char)*p))
        {
            p++;
        }
        if (*p != '\0')
        {
            printf("error. there is a junk after the number. line: %d\n", *line_num);
            (*errors)++;
            return -1;
        }

        addressing_method = 0;
    }
    else if (word[0] == 'r' && (word[1] == '0' || word[1] == '1' || word[1] == '2' || word[1] == '3' || word[1] == '4' || word[1] == '5' || word[1] == '6' || word[1] == '7'))
    { /* Direct register address */
        addressing_method = 3;
    }

    else if (strchr(word, '['))
    { /* perform tests and if it is a matrix, we will check that it is correct. */
        first_bracket = strchr(word, '[');
        if (first_bracket != NULL)
        {
            second_bracket = strchr(first_bracket + 1, ']');
            if (second_bracket != NULL)
            {
                third_bracket = strchr(second_bracket + 1, '[');
                if (third_bracket != NULL)
                {
                    fourth_bracket = strchr(third_bracket + 1, ']');
                    degel_matrix = 1;
                }
            }
        }
        if (degel_matrix == 1)
        {

            int ok1 = (first_bracket[1] == 'r' &&
                       first_bracket[2] >= '0' && first_bracket[2] <= '7' &&
                       second_bracket == first_bracket + 3);
            int ok2 = (third_bracket[1] == 'r' &&
                       third_bracket[2] >= '0' && third_bracket[2] <= '7' &&
                       fourth_bracket == third_bracket + 3);
            if (ok1 && ok2 && fourth_bracket[1] == '\0')
            {
                addressing_method = 2;
                /* Matrix access addressing */
            }
        }
    }
    else
    { /* Direct addressing */
        addressing_method = 1;
    }
    return addressing_method;
}

int instruct_in_binary(char *word, int *opcode)
{ /* This function returns the opcode number for each command. */

    if (strcmp(word, "mov") == 0)
    {
        *opcode = 0;
    }
    if (strcmp(word, "cmp") == 0)
    {
        *opcode = 1;
    }
    if (strcmp(word, "add") == 0)
    {
        *opcode = 2;
    }
    if (strcmp(word, "sub") == 0)
    {
        *opcode = 3;
    }
    if (strcmp(word, "not") == 0)
    {
        *opcode = 6;
    }
    if (strcmp(word, "clr") == 0)
    {
        *opcode = 5;
    }
    if (strcmp(word, "lea") == 0)
    {
        *opcode = 4;
    }
    if (strcmp(word, "inc") == 0)
    {
        *opcode = 7;
    }
    if (strcmp(word, "dec") == 0)
    {
        *opcode = 8;
    }
    if (strcmp(word, "jmp") == 0)
    {
        *opcode = 9;
    }
    if (strcmp(word, "bne") == 0)
    {
        *opcode = 10;
    }
    if (strcmp(word, "red") == 0)
    {
        *opcode = 11;
    }
    if (strcmp(word, "prn") == 0)
    {
        *opcode = 12;
    }
    if (strcmp(word, "jsr") == 0)
    {
        *opcode = 13;
    }
    if (strcmp(word, "rts") == 0)
    {
        *opcode = 14;
    }
    if (strcmp(word, "stop") == 0)
    {
        *opcode = 15;
    }
    return 0;
}

int second_pass(symbol_table *symbols, int *table_count, int *DC, int *data_words, int *sumDataWords, int *ICF,  const char *am_path)
{ /* The main function of the second pass */
    typedef struct
    { /* struct that temporarily keep the command word and its address. */
        char name[30];
        char address[30];
    } code_words;
    code_words words[100];
    int words_count = 0;
    typedef struct
    { /* struct that temporarily keep the extern word and its address. */
        char name[30];
        char address[30];
    } extern_nemes;
    int extern_count = 0;
    extern_nemes externs[100];
    int extern_exist = 0;
    int errors = 0;
    int line_num = 0;
    int IC = 100;
    char line[256];

    int instruct_word_bin = 0;  /* Command word */
    int operand_source_bin = 0; /* Word operand source */
    int operand_dest_bin = 0;   /* Target operand word */

    const char *input_name = am_path; /* keep same behavior */
    char stem[256];
    char ob_name[300];
    char ent_name[300];
    char ext_name[300];
    FILE *fp;

       /* derive stem from input_name and build output names */
    {
        size_t n = strlen(input_name);
        size_t k = (n >= 3 &&
                    input_name[n-3]=='.' && input_name[n-2]=='a' && input_name[n-1]=='m')
                   ? (n-3) : n;
        if (k >= sizeof(stem)) k = sizeof(stem) - 1;
        memcpy(stem, input_name, k);
        stem[k] = '\0';
    }

    /* ob_name = stem + ".ob" */
    {
        size_t s = strlen(stem);
        if (s > sizeof(ob_name) - 4) s = sizeof(ob_name) - 4; /* ".ob"+NUL */
        memcpy(ob_name, stem, s);
        ob_name[s] = '\0';
        strcat(ob_name, ".ob");
    }

    /* ent_name = stem + ".ent" */
    {
        size_t s = strlen(stem);
        if (s > sizeof(ent_name) - 5) s = sizeof(ent_name) - 5; /* ".ent"+NUL */
        memcpy(ent_name, stem, s);
        ent_name[s] = '\0';
        strcat(ent_name, ".ent");
    }

    /* ext_name = stem + ".ext" */
    {
        size_t s = strlen(stem);
        if (s > sizeof(ext_name) - 5) s = sizeof(ext_name) - 5; /* ".ext"+NUL */
        memcpy(ext_name, stem, s);
        ext_name[s] = '\0';
        strcat(ext_name, ".ext");
    }


    fp = fopen(input_name, "r");
    if (fp == NULL)
    {
        printf("error. the file is not open\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Removing unnecessary characters to prevent errors and bugs */
        char *moria;
        char *clean_line;
        char temp_line[256]; /* Copy line */
        char Dword[32];
        int degel_D = 0;             /* Saves the addressing method for the destination operand. */
        int degel_S = 0;             /* Saves the addressing method for the source operand. */
        int one_operand = 0;         /* There is one operand. */
        int two_operand = 0;         /* There are two operands. */
        char word_label[32];         /* Saves the label of the matrix. */
        char word_label1[32];        /* Saves the label of the matrix. */
        int row_matrix2 = 0;         /* Saves the register of the rows in the matrix. */
        int col_matrix2 = 0;         /* Saves the register of the columns in the matrix. */
        int row_matrix1 = 0;         /* Saves the register of the rows in the matrix. */
        int col_matrix1 = 0;         /* Saves the register of the columns in the matrix. */
        char word_address1[32];      /* save the label */
        char word_address2[32];      /* save the label */
        int word_InstantNum1 = 0;    /* Saves the immediate number */
        int word_InstantNum2 = 0;    /* Saves the immediate number */
        int register_num1 = 0;       /* save the register number */
        int register_num2 = 0;       /* save the register number */
        int source_register = 0;     /* flag that tel if the source operand is a register. */
        int dest_register = 0;       /* flag that tel if the target operand is a register. */
        int OneWordToRegisters = 0;  /* A flag that tells us if both source and destination are registers then we will only be able to write one word */
        int operand_dest_bin1 = 0;   /* Here we put the word for the two registers of the matrix */
        int operand_source_bin1 = 0; /* Here we put the word for the two registers of the matrix */
        int has_matrix_word = 0;     /* flag */
        char address_base4_m[32];
        char base4_m[6];
        char address_base4[32];
        char base4[6];
        int found_instruction = 0;
        const char *Instructions[] = {
            "mov", "cmp", "add", "sub", "not", "clr", "lea", "inc", "dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop"};
        int i;
        int opcode = 0;
        int opS = 0;                       /* The addressing method for the source operand */
        int opD = 0;                       /* The addressing method for the target operand */
        char *word;

        line[strcspn(line, "\r\n")] = '\0';
        moria = strchr(line, ';');
        if (moria)
        {
            *moria = '\0';
        }
        clean_line = skip_spaces(line);
        strcpy(temp_line, line);
        line_num++;

        word = strtok(clean_line, " \t,\r\n");
        if (word == NULL)
        {
            continue;
        }

        if (word[strlen(word) - 1] == ':')
        { /* Skipping a label */
            word = strtok(NULL, " \t,\r\n");
            if (word == NULL)
            {
                continue;
            }
        }

        if (strcmp(word, ".extern") == 0)
        { /* Skipping a extern */
            continue;
        }
        if (strcmp(word, ".entry") == 0)
        { /* If we found an entry, we will look for the label name in the symbol table and mark it 1. */
            int found_entry_table = 0;
            char entry_label_name[32];
            int j;
            word = strtok(NULL, " \t,\r\n");
            strcpy(entry_label_name, word);
            for (j = 0; j < *table_count; j++)
            {

                if (strcmp(entry_label_name, symbols[j].name) == 0)
                {
                    found_entry_table = 1;
                    if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                    {
                        symbols[j].is_entry = 1;
                        break;
                    }
                    else if (strcmp(symbols[j].type, "EXTERNAL") == 0)
                    {
                        printf("error. The label is marked as extern even though it should be entry line: %d\n", line_num);
                        errors++;
                    }
                }
            }
            if (found_entry_table == 0)
            {

                printf("error. The label does not exist in the symbol table, although it should be - line: %d\n", line_num);
                errors++;
            }
            continue;
        }
        if (word[0] == ';')
        {
            continue;
        }
        if (strcmp(word, ".data") == 0 || strcmp(word, ".string") == 0 || strcmp(word, ".mat") == 0)
        { /* Skipping a .data .string .mat */
            continue;
        }

        for (i = 0; i < 16; i++)
        {

            if (strcmp(Instructions[i], word) == 0)
            {
                found_instruction = 1;
                break;
            }
        }

        if (found_instruction == 1) /* the word is a instruction */
        {
            instruct_word_bin = 0;
            instruct_in_binary(word, &opcode); /* Sending to a function that will return me the opcode of this command */
            instruct_word_bin = opcode << 6;   /* Adds the opcode to the command word */

            if (strchr(temp_line, ',') != NULL) /* if there is two operands */
            {
                two_operand = 1;
                word = strtok(NULL, " \t,\r\n"); /* Source operand */
                if (word == NULL)
                {
                    printf("error. there is no word - - line: %d\n", line_num);
                    errors++;
                }

                opS = addressing_method_type1(word, &errors, &line_num); /* The addressing method for the source operand */
                if (opS == -1)
                {
                    printf("error. there is a Problem with the instant number - line: %d\n", line_num);
                    errors++;
                }

                if (opS == 0)
                {
                    /* add 00 to the word in place of the source operand */
                    instruct_word_bin |= 0 << 4;
                    degel_S = 0;                       /* Operand flag Source addressing method 0 */
                    word_InstantNum1 = atoi(word + 1); /* keeping the immediate number in a variable */
                }
                if (opS == 1)
                {
                    /* add 01 to the word in place of the source operand */
                    instruct_word_bin |= 1 << 4;
                    degel_S = 1;                 /* Operand flag Source addressing method 1 */
                    strcpy(word_address1, word); /* keeping the address in a variable */
                }
                if (opS == 2)
                {
                    /* add 10 to the word in place of the source operand */
                    instruct_word_bin |= 2 << 4;
                    degel_S = 2; /* Operand flag Source addressing method 2 */
                    {
                        char *p1 = strchr(word, '[');
                        int len = (int)(p1 - word);
                        strncpy(word_label, word, len); /* keeping the label name in a variable */
                        word_label[len] = '\0';
                        if (p1[1] == 'r' && isdigit((unsigned char)p1[2]))
                        {
                            row_matrix1 = p1[2] - '0'; /* keeping the row number */
                        }
                        else
                        {
                            printf("error. The format is incorrect, there should be two parentheses after the label name and it is missing. line: %d\n", line_num);
                            errors++;
                        }
                        {
                            char *close_word = strchr(word, ']');
                            char *p2 = strchr(close_word, '[');
                            if (p2[1] == 'r' && isdigit((unsigned char)p2[2]))
                            {
                                col_matrix1 = p2[2] - '0'; /* keeping the col number */
                            }
                            else
                            {
                                printf("error. The format is incorrect, there should be two parentheses after the label name and it is missing. line: %d\n", line_num);
                                errors++;
                            }
                        }
                    }
                }
                if (opS == 3)
                {
                    /* add 11 to the word in place of the source operand */
                    source_register = 1;
                    instruct_word_bin |= 3 << 4;
                    degel_S = 3; /* Operand flag Source addressing method 3 */
                    {
                        char *p = strchr(word, 'r');
                        if (p[0] == 'r' && isdigit((unsigned char)p[1]))
                        {
                            register_num1 = p[1] - '0'; /* keeping the register number */
                        }
                        else
                        {
                            printf("error. The format is incorrect, there should be a register with a number here. line: %d\n", line_num);
                            errors++;
                        }
                    }
                }
                word = strtok(NULL, " \t,\r\n"); /* target operand */
                if (word == NULL)
                {
                    printf("error. there is no word - . line: %d\n", line_num);
                    errors++;
                }

                opD = addressing_method_type1(word, &errors, &line_num); /* The addressing method for the source operand */
                if (opD == -1)
                {
                    printf("error. there is a Problem with the instant number - line: %d\n", line_num);
                    errors++;
                }

                if (opD == 0)
                {
                    /* add 00 to the word in place of the target operand */
                    instruct_word_bin |= 0 << 2;
                    degel_D = 0;                       /* Operand flag target addressing method 0 */
                    word_InstantNum2 = atoi(word + 1); /* keeping the immediate number in a variable */
                }
                if (opD == 1)
                {
                    /* add 01 to the word in place of the target operand */
                    instruct_word_bin |= 1 << 2;
                    degel_D = 1;                 /* Operand flag target addressing method 1 */
                    strcpy(word_address2, word); /* keeping the address in a variable */
                }
                if (opD == 2)
                {
                    /* add 10 to the word in place of the target operand */
                    instruct_word_bin |= 2 << 2;
                    degel_D = 2; /* Operand flag target addressing method 2 */
                    {
                        char *p1 = strchr(word, '[');
                        int len = (int)(p1 - word);
                        strncpy(word_label1, word, len); /* keeping the label name in a variable */
                        word_label1[len] = '\0';
                        if (p1[1] == 'r' && isdigit((unsigned char)p1[2]))
                        {
                            row_matrix2 = p1[2] - '0'; /* keeping the row number */
                        }
                        else
                        {
                            printf("error. The format is incorrect, there should be two parentheses after the label name and it is missing . line: %d\n", line_num);
                            errors++;
                        }
                        {
                            char *close_word = strchr(word, ']');
                            char *p2 = strchr(close_word, '[');
                            if (p2[1] == 'r' && isdigit((unsigned char)p2[2]))
                            {
                                col_matrix2 = p2[2] - '0'; /* keeping the col number */
                            }
                            else
                            {
                                printf("error. The format is incorrect, there should be two parentheses after the label name and it is missing . line: %d\n", line_num);
                                errors++;
                            }
                        }
                    }
                }
                if (opD == 3)
                {
                    /* add 11 to the string in place of the target operand */
                    dest_register = 1;
                    instruct_word_bin |= 3 << 2;
                    degel_D = 3; /* Operand flag target addressing method 3 */
                    {
                        char *p = strchr(word, 'r');
                        if (p[0] == 'r' && isdigit((unsigned char)p[1]))
                        {
                            register_num2 = p[1] - '0'; /* keeping the register number */
                        }
                        else
                        {
                            printf("error. The format is incorrect, there should be a register with a number here . line: %d\n", line_num);
                            errors++;
                        }
                    }
                }

                /* ARE */
                instruct_word_bin |= 0;
            }
            else /* or one operand or zero operand */
            {
                word = strtok(NULL, " \t,\r\n");
                if (word == NULL) /* no operand */
                {
                    instruct_word_bin |= 0 << 4;
                    instruct_word_bin |= 0 << 2;
                }
                else
                { /* one operand */
                    one_operand = 1;
                    strcpy(Dword, word);
                    opD = addressing_method_type1(word, &errors, &line_num); /* Operand addressing method */
                    if (opD == -1)
                    {
                        printf("error. there is a Problem with the instant number - line: %d\n", line_num);
                        errors++;
                    }

                    instruct_word_bin |= 0 << 4;
                    if (opD == 0)
                    {
                        /* add 00 to the word in place of the target operand */
                        instruct_word_bin |= 0 << 2;
                        degel_D = 0;                       /* Operand flag target addressing method 0 */
                        word_InstantNum1 = atoi(word + 1); /* keeping the immediate number in a variable */
                    }
                    if (opD == 1)
                    {
                        /* add 01 to the word in place of the target operand */
                        instruct_word_bin |= 1 << 2;
                        degel_D = 1;                 /* Operand flag target addressing method 1 */
                        strcpy(word_address1, word); /* keeping the address in a variable */
                    }
                    if (opD == 2)
                    {
                        /* add 10 to the word in place of the target operand */
                        instruct_word_bin |= 2 << 2;
                        degel_D = 2; /* Operand flag target addressing method 2 */
                        {
                            char *p1 = strchr(word, '[');
                            int len = (int)(p1 - word);
                            strncpy(word_label, word, len); /* keeping the label word in a variable */
                            word_label[len] = '\0';
                            if (p1[1] == 'r' && isdigit((unsigned char)p1[2]))
                            {
                                row_matrix1 = p1[2] - '0'; /* keeping the row number */
                            }
                            else
                            {
                                printf("error. The format is incorrect, there should be two parentheses after the label name and it is missing . line: %d\n", line_num);
                                errors++;
                            }
                            {
                                char *close_word = strchr(word, ']');
                                char *p2 = strchr(close_word, '[');
                                if (p2[1] == 'r' && isdigit((unsigned char)p2[2]))
                                {
                                    col_matrix1 = p2[2] - '0'; /* keeping the col number */
                                }
                                else
                                {
                                    printf("error. The format is incorrect, there should be two parentheses after the label name and it is missing . line: %d\n", line_num);
                                    errors++;
                                }
                            }
                        }
                    }
                    if (opD == 3)
                    {
                        /* add 11 to the word in place of the target operand */
                        instruct_word_bin |= 3 << 2;
                        degel_D = 3; /* Operand flag target addressing method 3 */
                        {
                            char *p = strchr(word, 'r');
                            if (p[0] == 'r' && isdigit((unsigned char)p[1]))
                            {
                                register_num1 = p[1] - '0'; /* keeping the register number */
                            }
                            else
                            {
                                printf("error. The format is incorrect, there should be a register with a number here . line: %d\n", line_num);
                                errors++;
                            }
                        }
                    }
                }

                /* ARE */
                instruct_word_bin |= 0;
            }

            {
                char base4_loc[6];
                char address_base4_loc[32];
                conversion_base_4(IC, address_base4_loc);        /* Convert IC to base four address */
                conversion_base_4(instruct_word_bin, base4_loc); /* Convert the command word to base four */
                {
                    code_words *c = &words[words_count++];       /* and keeping them in the next place in the struct */
                    strcpy(c->name, base4_loc);
                    strcpy(c->address, address_base4_loc + 1);
                }
                IC += 1;
            }
        }
        else
        {
            printf("error.There is no command here\n");
            continue;
        }
        if (source_register == 1 && dest_register == 1)
        { /* Checking if both operands are registers, so we know if to write only one word for them */
            OneWordToRegisters = 1;
        }

        /* writing the operand words
           operand_source_bin  - Source operand word
           operand_dest_bin - target operand word */

        if (one_operand == 1)
        {
            operand_dest_bin = 0;
            operand_dest_bin1 = 0; /* word for the registres of matrix */

            if (degel_D == 0)
            {
                operand_dest_bin |= ((unsigned)word_InstantNum1 & 0x3FFu) << 2; /* Adding the immediate number to the word */

                operand_dest_bin |= 0; /* ARE */
            }
            else if (degel_D == 1)
            {
                int found_lable = 0;
                int j;
                for (j = 0; j < *table_count; j++)
                {

                    if (strcmp(word_address1, symbols[j].name) == 0) /* Checking if the label is in the symbol table */
                    {
                        found_lable = 1;
                        operand_dest_bin |= symbols[j].address << 2; /* add the label address to the word */

                        if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                        {
                            /*   R (Relocatable) label = 10 */
                            operand_dest_bin |= 2; /* ARE */
                        }
                        else
                        {
                            /* E (External) label = 01 */
                            operand_dest_bin |= 1; /* ARE */
                            extern_exist++;
                            /* insert the extern label details into the struct */
                            {
                                extern_nemes *e = &externs[(extern_count)++];
                                strcpy(e->name, word_address1);
                                {
                                    char address_base4_loc[32];
                                    conversion_base_4(IC, address_base4_loc);
                                    strcpy(e->address, address_base4_loc);
                                }
                            }
                        }
                        break;
                    }
                }
                if (found_lable == 0)
                {

                    printf("error. the label not in the symbols table . line: %d\n", line_num);
                    errors++;
                }
            }
            else if (degel_D == 2)
            {
                int found_label = 0;
                int j;
                for (j = 0; j < *table_count; j++)
                {

                    if (strcmp(word_label, symbols[j].name) == 0) /* Checking if the label is in the symbol table */
                    {
                        operand_dest_bin |= symbols[j].address << 2; /* add the label address to the word */

                        if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                        {
                            /*   R (Relocatable) label = 10 */
                            operand_dest_bin |= 2; /* ARE */
                        }
                        else
                        {
                            /* E (External) label = 01 */
                            operand_dest_bin |= 1; /* ARE */
                            extern_exist++;
                            /* insert the extern label details into the struct */
                            {
                                extern_nemes *e = &externs[(extern_count)++];
                                strcpy(e->name, word_label);
                                {
                                    char address_base4_loc[32];
                                    conversion_base_4(IC, address_base4_loc);
                                    strcpy(e->address, address_base4_loc);
                                }
                            }
                        }
                        found_label = 1;
                        break;
                    }
                }
                if (found_label == 0)
                {
                    printf("error. The matrix label is not in the symbol table . line: %d\n", line_num);
                    errors++;
                }

                operand_dest_bin1 |= row_matrix1 << 6; /* First word for the address of the matrix */
                operand_dest_bin1 |= col_matrix1 << 2; /* Word for both row and column registers */
                operand_dest_bin1 |= 0;                /* ARE */

                conversion_base_4(operand_dest_bin1, base4_m); /* send the word to a function that converts the word to base four. */
                has_matrix_word = 1;
            }
            else if (degel_D == 3)
            {
                operand_dest_bin |= 0 << 6;             /* Zero-filled because there is no source operand */
                operand_dest_bin |= register_num1 << 2; /* fill the register number in the destination operand */
                operand_dest_bin |= 0;                  /* ARE */
            }

            conversion_base_4(IC, address_base4);       /* Convert IC to base four address */
            conversion_base_4(operand_dest_bin, base4); /* Convert the target operand word to base four */
            /* keep the word and her address in the struct */
            {
                code_words *c = &words[words_count++];
                strcpy(c->name, base4);
                strcpy(c->address, address_base4 + 1);
            }
            IC += 1;
            if (has_matrix_word == 1)
            {
                /* If one of our operands is a matrix, we will also store the second word of the matrix in the struct to print it later. */
                conversion_base_4(IC, address_base4_m);
                {
                    code_words *c = &words[words_count++];
                    strcpy(c->name, base4_m);
                    strcpy(c->address, address_base4_m + 1);
                }
                IC += 1;
                has_matrix_word = 0;
            }
        }
        /* there are two operands we will write a word for every operand */
        else if (two_operand == 1)
        {

            /* source operand */
            operand_source_bin = 0;
            operand_source_bin1 = 0;

            if (degel_S == 0)
            {
                operand_source_bin |= ((unsigned)word_InstantNum1 & 0x3FFu) << 2; /* Adding the immediate number to the word */
                operand_source_bin |= 0;                                          /* ARE */
            }
            else if (degel_S == 1)
            {
                int found_lable = 0;
                int j;
                for (j = 0; j < *table_count; j++)
                {

                    if (strcmp(word_address1, symbols[j].name) == 0) /* Checking if the label is in the symbol table */
                    {
                        found_lable = 1;
                        operand_source_bin |= symbols[j].address << 2; /* add the label address to the word */

                        if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                        {
                            /*   R (Relocatable) label = 10 */
                            operand_source_bin |= 2; /* ARE */
                        }
                        else
                        {
                            /* E (External) label = 01 */
                            operand_source_bin |= 1; /* ARE */
                            extern_exist++;
                            /* insert the extern label details into the struct */
                            {
                                extern_nemes *e = &externs[(extern_count)++];
                                strcpy(e->name, word_address1);
                                {
                                    char address_base4_loc[32];
                                    conversion_base_4(IC, address_base4_loc);
                                    strcpy(e->address, address_base4_loc);
                                }
                            }
                        }
                        break;
                    }
                }
                if (found_lable == 0)
                {

                    printf("error. the label not in the symbols table  . line: %d\n", line_num);
                    errors++;
                }
            }
            else if (degel_S == 2)
            {
                int found_label = 0;
                int j;
                for (j = 0; j < *table_count; j++)
                {

                    if (strcmp(word_label, symbols[j].name) == 0) /* Checking if the label is in the symbol table */
                    {
                        operand_source_bin |= symbols[j].address << 2; /* add the label address to the word */

                        if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                        {
                            /*   R (Relocatable) label = 10 */
                            operand_source_bin |= 2; /* ARE */
                        }
                        else
                        {
                            /* E (External) label = 01 */
                            operand_source_bin |= 1; /* ARE */
                            extern_exist++;
                            /* insert the extern label details into the struct */
                            {
                                extern_nemes *e = &externs[(extern_count)++];
                                strcpy(e->name, word_label);
                                {
                                    char address_base4_loc[32];
                                    conversion_base_4(IC, address_base4_loc);
                                    strcpy(e->address, address_base4_loc);
                                }
                            }
                        }
                        found_label = 1;
                        break;
                    }
                }
                if (found_label == 0)
                {
                    printf("error. The matrix label is not in the symbol table . line: %d\n", line_num);
                    errors++;
                }

                operand_source_bin1 |= row_matrix1 << 6; /* First word for the address of the matrix */
                operand_source_bin1 |= col_matrix1 << 2; /* Word for both row and column registers */
                operand_source_bin1 |= 0;                /* ARE */

                conversion_base_4(operand_source_bin1, base4_m); /* send the word to a function that converts the word to base four. */
                has_matrix_word = 1;
            }
            else if (degel_S == 3)
            {
                if (OneWordToRegisters == 1) /* If both operands are registers, we will write only one word for them. */
                {
                    operand_source_bin |= register_num1 << 6; /* Register number of destination operand */
                    operand_source_bin |= register_num2 << 2; /* Register number of source operand */
                    operand_source_bin |= 0;                  /* ARE */
                }
                else /* write word only to destination operand */
                {
                    operand_source_bin |= register_num1 << 6; /* Register number of destination operand */
                    operand_source_bin |= 0 << 2;             /* zero for source operand */
                    operand_source_bin |= 0;                  /* ARE */
                }
            }

            {
                char base4_loc[6];
                char address_base4_loc[32];
                conversion_base_4(IC, address_base4_loc);         /* Convert IC to base four address */
                conversion_base_4(operand_source_bin, base4_loc); /* Convert the source operand word to base four */
                /* keep the word and her address in the struct */
                {
                    code_words *c = &words[words_count++];
                    strcpy(c->name, base4_loc);
                    strcpy(c->address, address_base4_loc + 1);
                }
                IC += 1;
            }

            if (has_matrix_word == 1)
            {
                /* If one of our operands is a matrix, we will also store the second word of the matrix in the struct to print it later. */
                conversion_base_4(IC, address_base4_m);
                {
                    code_words *c = &words[words_count++];
                    strcpy(c->name, base4_m);
                    strcpy(c->address, address_base4_m + 1);
                }
                IC += 1;
                has_matrix_word = 0;
            }

            /* target operand */
            operand_dest_bin = 0;
            operand_dest_bin1 = 0;
            if (degel_D == 0)
            {
                operand_dest_bin |= ((unsigned)word_InstantNum2 & 0x3FFu) << 2; /* Adding the immediate number to the word */

                operand_dest_bin |= 0; /* ARE */
            }
            else if (degel_D == 1)
            {
                int found_lable = 0;
                int j;
                for (j = 0; j < *table_count; j++)
                {

                    if (strcmp(word_address2, symbols[j].name) == 0) /* Checking if the label is in the symbol table */
                    {
                        found_lable = 1;
                        operand_dest_bin |= symbols[j].address << 2; /* add the label address to the word */

                        if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                        {
                            /*   R (Relocatable) label = 10 */
                            operand_dest_bin |= 2; /* ARE */
                        }
                        else
                        {
                            /* E (External) label = 01 */
                            operand_dest_bin |= 1; /* ARE */
                            extern_exist++;
                            /* insert the extern label details into the struct */
                            {
                                extern_nemes *e = &externs[(extern_count)++];
                                strcpy(e->name, word_address2);
                                {
                                    char address_base4_loc[32];
                                    conversion_base_4(IC, address_base4_loc);
                                    strcpy(e->address, address_base4_loc);
                                }
                            }
                        }
                        break;
                    }
                }
                if (found_lable == 0)
                {

                    printf("error. the label not in the symbols table . line: %d\n", line_num);
                    errors++;
                }
            }
            else if (degel_D == 2)
            {
                int found_label = 0;
                int j;
                for ( j = 0; j < *table_count; j++)
                {

                    if (strcmp(word_label1, symbols[j].name) == 0) /* Checking if the label is in the symbol table */
                    {
                        operand_dest_bin |= symbols[j].address << 2; /* add the label address to the word */

                        if (strcmp(symbols[j].type, "DATA") == 0 || strcmp(symbols[j].type, "CODE") == 0)
                        {
                            /*   R (Relocatable) label = 10 */
                            operand_dest_bin |= 2; /* ARE */
                        }
                        else
                        {
                            /* E (External) label = 01 */
                            operand_dest_bin |= 1; /* ARE */
                            extern_exist++;
                            /* insert the extern label details into the struct */
                            {
                                extern_nemes *e = &externs[(extern_count)++];
                                strcpy(e->name, word_label1);
                                {
                                    char address_base4_loc[32];
                                    conversion_base_4(IC, address_base4_loc);
                                    strcpy(e->address, address_base4_loc);
                                }
                            }
                        }
                        found_label = 1;
                        break;
                    }
                }
                if (found_label == 0)
                {
                    printf("error. The matrix label is not in the symbol table . line: %d\n", line_num);
                    errors++;
                }

                operand_dest_bin1 |= row_matrix2 << 6; /* First word for the address of the matrix */
                operand_dest_bin1 |= col_matrix2 << 2; /* Word for both row and column registers */
                operand_dest_bin1 |= 0;                /* ARE */

                conversion_base_4(operand_dest_bin1, base4_m); /* send the word to a function that converts the word to base four. */
                has_matrix_word = 1;
            }
            else if (degel_D == 3)
            {
                if (OneWordToRegisters == 0) /* If only one operand is a register, we write it now */
                {
                    operand_dest_bin |= 0 << 6;             /* zero for destination operand */
                    operand_dest_bin |= register_num2 << 2; /* Register number of source operand */
                    operand_dest_bin |= 0;                  /* ARE */
                }
            }
            /* If only one of the operands is a register, we enter the operand details into the structure as usual. */
            if (OneWordToRegisters == 0)
            {
                char base4_loc[6];
                char address_base4_loc[32];
                conversion_base_4(IC, address_base4_loc);
                conversion_base_4(operand_dest_bin, base4_loc);
                {
                    code_words *c = &words[words_count++];
                    strcpy(c->name, base4_loc);
                    strcpy(c->address, address_base4_loc + 1);
                }

                IC += 1;
                /* If there is also a matrix word, we will insert that too. */
                if (has_matrix_word == 1)
                {
                    conversion_base_4(IC, address_base4_m);
                    {
                        code_words *c = &words[words_count++];
                        strcpy(c->name, base4_m);
                        strcpy(c->address, address_base4_m + 1);
                    }

                    IC += 1;
                    has_matrix_word = 0;
                }
            }
        }
    }
    if (errors == 0) /* If there were no errors in the file, we open the files and print the words to them. */
    {
        FILE *obFile = fopen(ob_name, "w"); /* open file ob to write the code and data words */
        if (obFile == NULL)
        {
            printf("error. the file is not open\n");
            return 1;
        }
        /* convert the IC DC to base four and write them as a title at the top of the file */
        {
            char title_IC[10];
            char title_DC[10];
            int IC_PRINT = *ICF - 100;
            conversion_base_4(IC_PRINT, title_IC);
            conversion_base_4(*DC, title_DC);

            /* clear all the zeros at the beginning of the word IC */
            {
                char *IC_clean = title_IC;
                while (*IC_clean == 'a' && IC_clean[1] != '\0')
                {
                    IC_clean++;
                }
                /* clear all the zeros at the beginning of the word DC */
                {
                    char *DC_clean = title_DC;
                    while (*DC_clean == 'a' && DC_clean[1] != '\0')
                    {
                        DC_clean++;
                    }
                    /* print IC DC title */
                    fprintf(obFile, "  %s\t%s\n", IC_clean, DC_clean);
                }
            }
        }
        /* print all the code words and their address */
        {
            int i;
            for (i = 0; i < words_count; i++)
            {
                fprintf(obFile, "%s\t%s\n", words[i].address, words[i].name);
            }
        }
        /* print all the data words and their address */
        {
            int i;
            for (i = 0; i < *sumDataWords; i++)
            {
                char word_data[32];
                char address_data[32];

                conversion_base_4(*ICF, address_data);
                conversion_base_4(data_words[i], word_data);

                fprintf(obFile, "%s\t%s\n", address_data + 1, word_data);
                (*ICF)++;
            }
        }
        /* closing file */
        fclose(obFile);

        {
            int entry_exist = 0;
            int i;
            /* check if there is entry in the file */
            for (i = 0; i < *table_count; i++)
            {
                if (symbols[i].is_entry == 1)
                {
                    entry_exist = 1;
                    break;
                }
            }
            if (entry_exist == 1)
            {
                FILE *entFile = fopen(ent_name, "w"); /* open entry file */
                if (entFile == NULL)
                {
                    printf("error. the file is not open\n");
                    return 1;
                }
                for (i = 0; i < *table_count; i++)
                { /* print all the entry label from the symbol table */

                    if (symbols[i].is_entry == 1)
                    {
                        char address_base4_loc[32];
                        conversion_base_4(symbols[i].address, address_base4_loc);
                        fprintf(entFile, "%s\t%s\n", symbols[i].name, address_base4_loc + 1);
                    }
                }
                /* closing file */
                fclose(entFile);
            }
        }
        /* check if there is extern */
        if (extern_exist > 0)
        {
            FILE *extFile = fopen(ext_name, "w"); /* open extern file */
            if (extFile == NULL)
            {
                printf("error. the file is not open\n");
                return 1;
            }
            {
                int i;
                for (i = 0; i < extern_count; i++)
                {
                    /* print all the extern label from the symbol table */

                    fprintf(extFile, "%s\t%s\n", externs[i].name, externs[i].address + 1);
                }
            }
            /* closing file */
            fclose(extFile);
        }
    }
    /* closing file */
    fclose(fp);
    if(errors>0){
        return 1;
    }
    return 0;
}

