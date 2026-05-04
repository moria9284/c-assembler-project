#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "first_pass.h"
#include <ctype.h>
#define MAX_SYMBOL 100
#define MAX_OP_INTRUC 16

typedef struct
{ /* Structure for each command */
    char name[10];
    int opcode;
    int srcMode[4]; /* Source operand */
    int dstMode[4]; /* Destination operand */
} instrAddrModes;
instrAddrModes instruct[MAX_OP_INTRUC];

int structs(char *word)
{ /* This function receives a word,
     checks what command it is and accordingly inserts it into the structure in the appropriate way,
     according to the opcode, source operand and destination operand that belong to it. */
    if ((strcmp(word, "mov")) == 0)
    { /* mov */
        instrAddrModes *i;
        i = &instruct[0];
        strcpy(i->name, "mov");
        i->opcode = 0;
        i->srcMode[0] = 0;
        i->srcMode[1] = 1;
        i->srcMode[2] = 2;
        i->srcMode[3] = 3;

        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "cmp") == 0)
    { /* cmp */
        instrAddrModes *i;
        i = &instruct[1];
        strcpy(i->name, "cmp");
        i->opcode = 1;
        i->srcMode[0] = 0;
        i->srcMode[1] = 1;
        i->srcMode[2] = 2;
        i->srcMode[3] = 3;

        i->dstMode[0] = 0;
        i->dstMode[1] = 1;
        i->dstMode[2] = 2;
        i->dstMode[3] = 3;
    }
    if (strcmp(word, "add") == 0)
    { /* add */
        instrAddrModes *i;
        i = &instruct[2];
        strcpy(i->name, "add");
        i->opcode = 2;
        i->srcMode[0] = 0;
        i->srcMode[1] = 1;
        i->srcMode[2] = 2;
        i->srcMode[3] = 3;

        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "sub") == 0)
    { /* sub */
        instrAddrModes *i;
        i = &instruct[3];
        strcpy(i->name, "sub");
        i->opcode = 3;
        i->srcMode[0] = 0;
        i->srcMode[1] = 1;
        i->srcMode[2] = 2;
        i->srcMode[3] = 3;

        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "lea") == 0)
    { /* lea */
        instrAddrModes *i;
        i = &instruct[4];
        strcpy(i->name, "lea");
        i->opcode = 4;
        i->srcMode[0] = 1;
        i->srcMode[1] = 2;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;

        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }

    if (strcmp(word, "clr") == 0)
    { /* clr */
        instrAddrModes *i;
        i = &instruct[5];
        strcpy(i->name, "clr");
        i->opcode = 5;

        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "not") == 0)
    { /* not */
        instrAddrModes *i;
        i = &instruct[6];
        strcpy(i->name, "not");
        i->opcode = 6;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "inc") == 0)
    { /* inc */
        instrAddrModes *i;
        i = &instruct[7];
        strcpy(i->name, "inc");
        i->opcode = 7;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "dec") == 0)
    { /* dec */
        instrAddrModes *i;
        i = &instruct[8];
        strcpy(i->name, "dec");
        i->opcode = 8;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "jmp") == 0)
    { /* jmp */
        instrAddrModes *i;
        i = &instruct[9];
        strcpy(i->name, "jmp");
        i->opcode = 9;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "bne") == 0)
    { /* bne */
        instrAddrModes *i;
        i = &instruct[10];
        strcpy(i->name, "bne");
        i->opcode = 10;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "jsr") == 0)
    { /* jsr */
        instrAddrModes *i;
        i = &instruct[11];
        strcpy(i->name, "jsr");
        i->opcode = 11;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "red") == 0)
    { /* red */
        instrAddrModes *i;
        i = &instruct[12];
        strcpy(i->name, "red");
        i->opcode = 12;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 1;
        i->dstMode[1] = 2;
        i->dstMode[2] = 3;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "prn") == 0)
    { /* prn */
        instrAddrModes *i;
        i = &instruct[13];
        strcpy(i->name, "prn");
        i->opcode = 13;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = 0;
        i->dstMode[1] = 1;
        i->dstMode[2] = 2;
        i->dstMode[3] = 3;
    }
    if (strcmp(word, "rts") == 0)
    { /* rts */
        instrAddrModes *i;
        i = &instruct[14];
        strcpy(i->name, "rts");
        i->opcode = 14;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = -1;
        i->dstMode[1] = -1;
        i->dstMode[2] = -1;
        i->dstMode[3] = -1;
    }
    if (strcmp(word, "stop") == 0)
    { /* stop */
        instrAddrModes *i;
        i = &instruct[15];
        strcpy(i->name, "stop");
        i->opcode = 15;
        i->srcMode[0] = -1;
        i->srcMode[1] = -1;
        i->srcMode[2] = -1;
        i->srcMode[3] = -1;
        i->dstMode[0] = -1;
        i->dstMode[1] = -1;
        i->dstMode[2] = -1;
        i->dstMode[3] = -1;
    }
    return 0;
}

char *skip_spaces(char *str)
{ /* A function that removes spaces or tabs from the beginning of a line */
    while (*str == ' ' || *str == '\t')
    {
        str++;
    }
    return str; /* Returns a clean line. */
}

int label_check(char *line, symbol_table *symbols, int *IC, int *DC, int *table_count, int *errors, int *line_num)
{ /* A function that checks labels */
    int name_in_use = 0;
    char *word;
    char temp_label_name[256];
    char label_name[256];
    char *v;
    int i;

    word = strtok(line, "\t\r\n ");
    if (word == NULL)
    {
        printf("error. we didn't find any word - line: %d\n", *line_num);
        (*errors)++;
        return 1;
    }
    if (word[strlen(word) - 1] == ':')
    { /* If we found a label */
        strcpy(temp_label_name, word); /* We will keep the label in a variable */
        v = strchr(temp_label_name, ':');
        if (v != NULL)
        {
            *v = '\0'; /* Removing the colons */
        }
        if (strlen(temp_label_name) > 30) /* Check that the label size is correct */
        {
            printf("error. the length of the lable too long - line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        else
        {
            strcpy(label_name, temp_label_name);
        }
        /* We will check the conditions required for the label */
        name_in_use = 0;
        for (i = 0; i < *table_count; i++)
        { /* check if the label exist in the label symbols */
            if (strcmp(label_name, symbols[i].name) == 0)
            {
                name_in_use = 1;
                break;
            }
        }
        if (!isalpha((unsigned char)label_name[0])) /* Checking if the first character is a letter */
            name_in_use = 1;
        for (i = 1; label_name[i] != '\0'; i++) /* Checking if the rest characters are letters */
        {
            if (!isalnum((unsigned char)label_name[i]))
            {
                name_in_use = 1;
                break;
            }
        }

        if (strcmp(label_name, ".entry") == 0 || strcmp(label_name, ".extern") == 0 ||
            strcmp(label_name, ".data") == 0 || strcmp(label_name, ".mat") == 0 || strcmp(label_name, ".string") == 0 ||
            strcmp(label_name, "mov") == 0 || strcmp(label_name, "cmp") == 0 || strcmp(label_name, "add") == 0 ||
            strcmp(label_name, "sub") == 0 || strcmp(label_name, "not") == 0 || strcmp(label_name, "clr") == 0 ||
            strcmp(label_name, "lea") == 0 || strcmp(label_name, "inc") == 0 || strcmp(label_name, "dec") == 0 ||
            strcmp(label_name, "jmp") == 0 || strcmp(label_name, "bne") == 0 || strcmp(label_name, "red") == 0 ||
            strcmp(label_name, "prn") == 0 || strcmp(label_name, "jsr") == 0 || strcmp(label_name, "rts") == 0 ||
            strcmp(label_name, "stop") == 0 || (label_name[0] == 'r' && label_name[1] >= '0' && label_name[1] <= '7' && label_name[2] == '\0') || name_in_use == 1)
        { /* Checking whether the name is an instruction/instruction/register name */
            printf("error. the name of the label exist in the symble lable or the name of the lable not good or the length of the label is too long. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        {
            symbol_table *t;
            t = &symbols[(*table_count)++]; /* Access the symbol table in the next place */

            word = strtok(NULL, "\t\r\n ");
            if (word == NULL)
            {
                strcpy(t->name, label_name); /* Fill in the label details in the symbol table. */
                t->address = *IC;
                strcpy(t->type, "CODE");
                return 1;
            }
            if (strcmp(word, ".extern") == 0 || strcmp(word, ".entry") == 0)
            {
                printf("error. label can't come before extern or entry. line: %d\n", *line_num);
                (*errors)++;
                return 1;
            }
            if (strcmp(word, ".string") == 0 || strcmp(word, ".data") == 0 || strcmp(word, ".mat") == 0)
            {                                   /* We will check if it is a data type so that we can determine in the symbol table what type the label is. */
                strcpy(t->name, label_name);    /* Fill in the label details in the symbol table. */
                t->address = *DC;
                strcpy(t->type, "DATA");
            }
            else
            {                                   /* If it is not of data type then it is commands and the label is of code type */
                strcpy(t->name, label_name);    /* Fill in the label details in the symbol table. */
                t->address = *IC;
                strcpy(t->type, "CODE");
            }
        }
    }

    return 0;
}
int check_SDM(int *DC, char *line, int *data_words, int *data_word_place, int *sumDataWords, int *errors, int *line_num)
{ /* A function checks cases with .string .data .mat to know how much to increase DC */

    char *word;
    int num_of_char = 0; /* Counts the characters in a string */
    int num_of_num = 0;  /* Count the numbers */

    if (strstr(line, ".string") != NULL)
    {                                   /*  found .string */
        char *a;                        /* pointer for the first gershayim */
        char *b;                        /* pointer for the second gershayim */
        int j;
        a = strchr(line, '"');
        if (a == NULL)
        {
            printf("error. there is a problem with the first Quotation marks in the string - line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        b = strchr(a + 1, '"');
        if (b == NULL)
        {
            printf("error. there is a problem with the second Quotation marks in the string - line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        word = strtok(b + 1, "\t\n ");

        if (word != NULL && strcmp(word, ";") != 0) /* Checking that there are no characters or garbage after the string */
        {

            printf("error. there are another chars in the line after the string - line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        else
        {
            num_of_char = (int)(b - a - 1); /* sum the number of characters */
            for (j = 1; j <= num_of_char; j++)
            {

                data_words[*data_word_place] = a[j]; /* We will insert into the array that stores the data words */
                (*sumDataWords)++;
                (*data_word_place)++;
            }
            data_words[*data_word_place] = 0;
            (*sumDataWords)++;
            (*data_word_place)++;

            *DC += num_of_char; /*  increase DC by the amount we found. */
            *DC += 1;           /* for the char of the ens of the string - \0 */
        }
    }
    else if (strstr(line, ".data") != NULL)
    {                                    /* found .data */
        word = strtok(line, " \t,\r\n"); /* Pulls the label from the line */
        if (word[strlen(word) - 1] == ':')
        {
            word = strtok(NULL, "\t "); /* Checks that the word after the label is data */
            if (strcmp(word, ".data") != 0)
            {
                printf("error. there is no data after the label - line: %d\n", *line_num);
                (*errors)++;
                return 1;
            }
        }

        while ((word = strtok(NULL, " \t,\r\n")) != NULL)
        { /* This loop sums and saves all the numbers after data */

            char *p = word;
            int val;
            if (*p == '+' || *p == '-') /* Skipping signs */
                p++;

            if (!isdigit((unsigned char)*p)) /* If it's not a number, we'll exit the program. */
            {
                printf("error. the number after data is not good - line: %d\n", *line_num);
                (*errors)++;
                return 1;
            }
            while (isdigit((unsigned char)*p))
                p++;
            if (*p != '\0') /* Checking that there is no garbage after the numbers */
            {
                printf("error: junk after number - line: %d\n", *line_num);
                return 1;
            }

            val = atoi(word);         /* Convert to number */
            if (val < -512 || val > 511) /* Check the range */
            {
                printf("error: out of 10-bit range - line: %d\n", *line_num);
                (*errors)++;
                return 1;
            }

            data_words[*data_word_place] = val; /* insert into the array that stores the data words */

            (*sumDataWords)++;
            (*data_word_place)++;
            num_of_num++; /* sum up the numbers */
        }

        *DC += num_of_num; /* increase DC by the amount we found. */
    }
    else if (strstr(line, ".mat"))
    { /* found .mat */

        char *p1;            /* Finding the first parenthesis */
        int rows;
        char *s1;
        char *p2;            /* Finding the second parenthesis */
        int cols;
        char *s2;
        int num_of_values;   /* rows * cols */
        int sum = 0;         /* Counts the number of values ​​in a row. */
        char *word1;
        char *p;
        int val;

        p1 = strchr(line, '[');
        if (p1 == NULL)
        { /* If it doesn't exist, there's a problem here because there's no matrix even though it says */
            printf("error. There is no matrix. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        rows = atoi(p1 + 1); /* extract the number of rows in the matrix */
        s1 = strchr(p1, ']');
        if (s1 == NULL)
        {
            printf("error. There is no second parenthesis. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        p2 = strchr(s1, '[');
        if (p2 == NULL)
        { /* If there are no second parentheses, it means that there is no matrix but a one-dimensional array. */
            printf("error. There is no matrix. line: %d\n", *line_num);
            return 1;
        }
        cols = atoi(p2 + 1); /* extract the number of columns in the matrix. */
        s2 = strchr(p2, ']');
        if (s2 == NULL)
        {
            printf("error. There is no second parenthesis. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }

        num_of_values = rows * cols; /* The number of values ​​that should be in the row */
        word1 = s2 + 1;

        for (word = strtok(word1, " \t,]\r\n"); word != NULL; word = strtok(NULL, " \t,]\r\n"))
        { /* loop that sums the number of elements */

            p = word;
            if (*p == '+' || *p == '-') /* Skipping signs */
                p++;

            if (!isdigit((unsigned char)*p)) /* If it's not a number, we'll exit the program */
            {
                printf("error: not a number - line: %d\n", *line_num);
                (*errors)++;
                return 1;
            }
            while (isdigit((unsigned char)*p))
                p++;
            if (*p != '\0')
            {
                printf("error: junk after number - line: %d\n", *line_num); /* Checking that there is no garbage after the numbers */
                (*errors)++;
                return 1;
            }

            val = atoi(word);         /* Convert to number */
            if (val < -512 || val > 511) /* Check the range */
            {
                printf("error: out of 10-bit range - line: %d\n", *line_num);
                (*errors)++;
                return 1;
            }

            data_words[*data_word_place] = val; /* insert into the array that stores the data words */
            (*sumDataWords)++;
            (*data_word_place)++;
            sum++;
        }
        if (sum != num_of_values)
        { /* Checking whether the number of values ​​in the matrix is ​​equal to the number of values ​​in the row */
            printf("error. The number of values is greater or less than the number of values in the matrix. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        else
        {
            *DC += num_of_values; /*  increase DC by the amount we found. */
        }
    }

    return 0;
}

int check_extern(symbol_table *symbols, int *table_count, char *line, int *errors, int *line_num)
{ /* checking extern */
    int name_in_use = 0;
    int external_exist = 0;
    char *word;
    char temp_label_name[256];
    char label_name[256];
    int i;

    word = strtok(line, "\t\n\r ");
    if (word == NULL)
    {
        printf("error. there is no word. line: %d\n", *line_num);
        (*errors)++;
        return 1;
    }

    if ((strcmp(word, ".extern") == 0))
    { /* we found the extern in the row */

        word = strtok(NULL, "\t\n\r "); /* pull out the label */
        if (word == NULL)
        {
            printf("error. there is nothing after extern. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        strcpy(temp_label_name, word); /*  keep the label in a variable */

        if (strlen(temp_label_name) > 30) /* Check that the label size is correct */
        {
            printf("error. the length of the lable too long - line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        else
        {
            strcpy(label_name, temp_label_name);
        }

        /* check the conditions required for the label */
        name_in_use = 0;
        for (i = 0; i < *table_count; i++)
        { /* check if the label exist in the label symbol */
            if (strcmp(label_name, symbols[i].name) == 0)
            {
                if (strcmp(symbols[i].type, "CODE") == 0 || strcmp(symbols[i].type, "DATA") == 0)
                {
                    name_in_use = 1;
                    break;
                }
                else if (strcmp(symbols[i].type, "EXTERNAL") == 0)
                {

                    external_exist = 1;
                }
            }
        }
        if (!isalpha((unsigned char)label_name[0])) /* check if the first character is a letter */
            name_in_use = 1;
        for (i = 1; label_name[i] != '\0'; i++) /* check if the rest characters are letters */
        {
            if (!isalnum((unsigned char)label_name[i]))
            {
                name_in_use = 1;
                break;
            }
        }

        if (strcmp(label_name, ".entry") == 0 || strcmp(label_name, ".extern") == 0 ||
            strcmp(label_name, ".data") == 0 || strcmp(label_name, ".mat") == 0 || strcmp(label_name, ".string") == 0 ||
            strcmp(label_name, "mov") == 0 || strcmp(label_name, "cmp") == 0 || strcmp(label_name, "add") == 0 ||
            strcmp(label_name, "sub") == 0 || strcmp(label_name, "not") == 0 || strcmp(label_name, "clr") == 0 ||
            strcmp(label_name, "lea") == 0 || strcmp(label_name, "inc") == 0 || strcmp(label_name, "dec") == 0 ||
            strcmp(label_name, "jmp") == 0 || strcmp(label_name, "bne") == 0 || strcmp(label_name, "red") == 0 ||
            strcmp(label_name, "prn") == 0 || strcmp(label_name, "jsr") == 0 || strcmp(label_name, "rts") == 0 ||
            strcmp(label_name, "stop") == 0 || (label_name[0] == 'r' && label_name[1] >= '0' && label_name[1] <= '7' && label_name[2] == '\0') || name_in_use == 1)
        { /* Checking if the name is an instruction/instruction/register name */
            printf("error. the name of the label exist in the symble lable or the name of the lable not good or the length of the label is too long. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        word = strtok(NULL, "\t\n\r ");
        if (word != NULL)
        {
            printf("error. There are other characters in addition to the label. line: %d\n", *line_num);
            (*errors)++;
            return 1;
        }
        
        if (external_exist == 0) /* If this label is not already in EXTERNAL */
        {
            symbol_table *t;
            t = &symbols[(*table_count)++]; /* allocate a new place in the symbol table */
            strcpy(t->name, label_name);    /* enter the label details into a table with an unknown address. */
            t->address = 0;
            strcpy(t->type, "EXTERNAL");
        }
    }
    else if ((strcmp(word, ".entry") == 0))
    { /* If it is not extern then it is an entry so we will ignore it for now */
        return 1;
    }
    return 0;
}
int addressing_method_type(char *word, int *errors, int *line_num)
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
int check_instruction_mode1(char *temp_instruct, int *IC, int *op2, int *errors, int *line_num)
{ /* this function receives a command and checks whether the addressing methods match the command. */

    instrAddrModes *bss = NULL; /* A new pointer that points to an array of command structures. */
    int i;
    int degel = 0;
    int j;

    for (i = 0; i < 16; i++)
    { /* go over the entire array of command structures. */
        if (strcmp(temp_instruct, instruct[i].name) == 0)
        {                        /* Until we find the structure of the current command */
            bss = &instruct[i];  /* the variable that will point to the structure of the current command in the array */
            break;
        }
    }
    if (!bss)
    {
        printf("error. unknown instruction '%s'. line: %d\n", temp_instruct, *line_num);
        (*errors)++;
        return 1;
    }
    for (j = 0; j < 4; j++)
    {
        if (bss->dstMode[j] == *op2)
        { /* Check if the addressing method for the source operand exists for this command */
            degel = 1;
            break;
        }
    }
    if (!degel)
    {
        printf("There is no match between the addressing method we found and the possible addressing methods for this command. line: %d\n", *line_num);
        (*errors)++;
        return 1;
    }

    return 0;
}

int check_instruction_mode2(char *temp_instruct, int *IC, int *op1, int *op2, int *errors, int *line_num)
{ /* this function receives two commands and checks whether the addressing methods match the commands. */

    instrAddrModes *bss = NULL; /* A new pointer that points to an array of command structures */
    int i;
    int degel = 0;
    int j;

    for (i = 0; i < 16; i++)
    { /* go over the entire array of command structures. */
        if (strcmp(temp_instruct, instruct[i].name) == 0)
        {                        /* Until we find the structure of the current command */
            bss = &instruct[i];  /* the variable that will point to the structure of the current command in the array */
            break;
        }
    }
    if (!bss)
    {
        printf("error. unknown instruction '%s'. line: %d\n", temp_instruct, *line_num);
        (*errors)++;
        return 1;
    }
    for (j = 0; j < 4; j++)
    {
        if (bss->srcMode[j] == *op1)
        { /* Check if the addressing method for the source operand exists for this command */
            degel = 1;
            break;
        }
    }
    if (!degel)
    {
        printf("There is no match between the addressing method we found and the possible addressing methods for this command. line: %d\n", *line_num);
        (*errors)++;
        return 1;
    }
    degel = 0;
    for (j = 0; j < 4; j++)
    {
        if (bss->dstMode[j] == *op2)
        { /* Check if the addressing method for the source operand exists for this command */
            degel = 1;
            break;
        }
    }
    if (!degel)
    {
        printf("There is no match between the addressing method we found and the possible addressing methods for this command.line: %d\n", *line_num);
        (*errors)++;
        return 1;
    }

    return 0;
}
int check_num_of_operand(char *word)
{ /* This function receives the word and checks what command it is and accordingly returns the number of operands that corresponds to that command. */
    int numOfOperand = 0;
    if ((strcmp(word, "stop") == 0) || (strcmp(word, "rts") == 0))
    {
        numOfOperand = 0;
    }
    else if ((strcmp(word, "prn") == 0) || (strcmp(word, "red") == 0) || (strcmp(word, "bne") == 0) ||
             (strcmp(word, "jmp") == 0) || (strcmp(word, "dec") == 0) || (strcmp(word, "inc") == 0) ||
             (strcmp(word, "clr") == 0) || (strcmp(word, "not") == 0) || (strcmp(word, "jsr") == 0))
    {
        numOfOperand = 1;
    }
    else if ((strcmp(word, "lea") == 0) || (strcmp(word, "sub") == 0) || (strcmp(word, "add") == 0) ||
             (strcmp(word, "cmp") == 0) || (strcmp(word, "mov") == 0))
    {
        numOfOperand = 2;
    }
    return numOfOperand;
}

int check_num_of_word1(int *op2, int *IC)
{ /* This function accepts the type of the operand and increments IC by the number of words required by the operand
     (also includes adding the instruction to IC). */
    if (*op2 == 0)
    {
        *IC += 2;
    }
    else if (*op2 == 1)
    {
        *IC += 2;
    }
    else if (*op2 == 2)
    {
        *IC += 3;
    }
    else if (*op2 == 3)
    {
        *IC += 2;
    }
    return 0;
}
int check_num_of_word2(int *op1, int *op2, int *IC)
{ /* This function accepts the type of the operand and increments IC by the number of words required by the operand
     (also includes adding the instruction to IC). */
    if (*op1 == 0 && *op2 == 0)
    {
        *IC += 3;
    }
    else if (*op1 == 0 && *op2 == 1)
    {
        *IC += 3;
    }
    else if (*op1 == 0 && *op2 == 2)
    {
        *IC += 4;
    }
    else if (*op1 == 0 && *op2 == 3)
    {
        *IC += 3;
    }
    else if (*op1 == 1 && *op2 == 0)
    {
        *IC += 3;
    }
    else if (*op1 == 1 && *op2 == 1)
    {
        *IC += 3;
    }
    else if (*op1 == 1 && *op2 == 2)
    {
        *IC += 4;
    }
    else if (*op1 == 1 && *op2 == 3)
    {
        *IC += 3;
    }
    else if (*op1 == 2 && *op2 == 0)
    {
        *IC += 4;
    }
    else if (*op1 == 2 && *op2 == 1)
    {
        *IC += 4;
    }
    else if (*op1 == 2 && *op2 == 2)
    {
        *IC += 5;
    }
    else if (*op1 == 2 && *op2 == 3)
    {
        *IC += 4;
    }
    else if (*op1 == 3 && *op2 == 0)
    {
        *IC += 3;
    }
    else if (*op1 == 3 && *op2 == 1)
    {
        *IC += 3;
    }
    else if (*op1 == 3 && *op2 == 2)
    {
        *IC += 4;
    }
    else if (*op1 == 3 && *op2 == 3)
    {
        *IC += 2;
    }
    return 0;
}
int check_instructions(int *IC, char *line, int *errors, int *line_num)
{ /* check instructions */
    char *srcMode1; /* Variable for target operand */
    char *dstMode1; /* Variable to source operand */
    int op1 = 0;    /* variable in which we will keep the addressing method number for the source operand. */
    int op2 = 0;    /* variable in which we will keep the addressing method number for the target operand. */
    char *word;
    char temp_instruct[10];
    const char *Instructions[] = {
        "mov", "cmp", "add", "sub", "not", "clr", "lea", "inc", "dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop"};
    int i;

    word = strtok(line, " \t\r\n");
    if (word == NULL)
    {
        printf("error. we didn't find any word -line: %d\n", *line_num);
        (*errors)++;
        return 1;
    }
    if (word[strlen(word) - 1] == ':') /* If there is a label in a line, we will skip it */
    {
        word = strtok(NULL, " \t\r\n");
        if (word == NULL) /* and if there is nothing after it, we will continue to the next line */
        {

            return 0;
        }
    }

    for (i = 0; i < 16; i++)
    {

        if (strcmp(Instructions[i], word) == 0) /* Checking that the word is a command from the array */
        {

            strcpy(temp_instruct, word);

            if (check_num_of_operand(temp_instruct) == 0) /* If this instruction has no operands, we will add one to IC. */
            {
                *IC += 1;
            }
            else if (check_num_of_operand(temp_instruct) == 1) /* If the number of operands for the instruction is one */
            {
                int c_i_m1;
                dstMode1 = strtok(NULL, " \t,\r\n"); /* Target operand */
                if (dstMode1 == NULL)
                {
                    printf("error. There is no destination operand but there should be! line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }
                op2 = addressing_method_type(dstMode1, errors, line_num); /* The addressing method of this operand */
                if (op2 == -1)
                {
                    printf("error. There are invalid values ​​at address 0. line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }
                c_i_m1 = check_instruction_mode1(temp_instruct, IC, &op2, errors, line_num); /* Checking the correspondence between the number of operands and the instruction */
                if (c_i_m1 == 1)
                {
                    printf("error. the function check_instruction_mode1 not OK. line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }
                check_num_of_word1(&op2, IC); /* increase IC */
            }
            else if (check_num_of_operand(temp_instruct) == 2) /* If the number of operands for the instruction is two */
            {
                int c_i_m2;
                char *comma;
                char *p;
                char *q;

                srcMode1 = strtok(NULL, "\t "); /* source operand */
                if (srcMode1 == NULL)
                {
                    printf("error. there is no Source operand - line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }
                comma = strchr(srcMode1, ','); /* Checking the comma if it is adjacent to the first operand */
                if (comma)
                {

                    *comma = '\0'; /* cut the comma. */
                    p = comma + 1;
                    while (*p == ' ' || *p == '\t')
                    { /* We will skip over commas and tabs until we find the target operand
                         if there is no space between it and the source operand. */
                        p++;
                    }
                    if (*p == '\0')
                    {
                        dstMode1 = strtok(NULL, "\t "); /* Destination operand in the gap with the source operand */
                    }
                    else
                    {
                        dstMode1 = p; /* Destination operand without space with source operand */
                    }
                    if (dstMode1 == NULL)
                    {
                        printf("error. there is no destination operand - line: %d\n", *line_num);
                        (*errors)++;
                        return 1;
                    }
                }
                else /* If the comma is not adjacent to the first operand */
                {
                    q = strtok(NULL, "\t "); /* remove the comma. */
                    if (!q || strcmp(q, ",") != 0)
                    {
                        printf("error. There is no comma between the two operands.. line: %d\n", *line_num);
                        (*errors)++;
                        return 1;
                    }

                    dstMode1 = strtok(NULL, "\t "); /* extract the target operand */
                    if (dstMode1 == NULL)
                    {
                        printf("error. there is no destination operand - line: %d\n", *line_num);
                        (*errors)++;
                        return 1;
                    }
                }

                op1 = addressing_method_type(srcMode1, errors, line_num); /* The addressing method of the source operand */
                if (op1 == -1)
                {
                    printf("error. There are invalid values ​​at address 0. line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }

                op2 = addressing_method_type(dstMode1, errors, line_num); /* The addressing method of the target operand */
                if (op2 == -1)
                {
                    printf("error. There are invalid values ​​at address 0. line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }

                c_i_m2 = check_instruction_mode2(temp_instruct, IC, &op1, &op2, errors, line_num); /* Checking the correspondence between the number of operands and the instruction */
                if (c_i_m2 == 1)
                {
                    printf("error. the function check_instruction_mode2 not OK. line: %d\n", *line_num);
                    (*errors)++;
                    return 1;
                }
                check_num_of_word2(&op1, &op2, IC); /* increase IC */
            }

            break;
        }
    }

    return 0;
}

void fill_struct()
{ /* This function fills each command with its details in its own structure - opcode, operands */

    structs("mov");
    structs("cmp");
    structs("add");
    structs("sub");
    structs("not");
    structs("clr");
    structs("lea");
    structs("inc");
    structs("dec");
    structs("jmp");
    structs("bne");
    structs("red");
    structs("prn");
    structs("jsr");
    structs("rts");
    structs("stop");
}

int first_pass(symbol_table *symbols, int *IC, int *DC, int *table_count, int *data_words, int *sumDataWords, int *ICF,const char *am_path)
{ /* the main function in this pass */

    int errors = 0; /* a follow-up variable that summed up the errors for us */
    int line_num = 0; /* implement this function. */
    int data_word_place = 0;
    FILE *fp;
    char line[256];
    char *clean_line;
    int i;
    const char *input_name = am_path; /* Opening the file for reading (kept the same behavior) */

    fill_struct();

    fp = fopen(input_name, "r");
    if (fp == NULL)
    {
        printf("error. the file is not open\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        int gershaim = 0;
        char *p = line;
        char temp_line1[256];
        char temp_line2[256];
        char temp_line3[256];
        char temp_line4[256];

        line[strcspn(line, "\r\n")] = '\0'; /* Removing \r\n to avoid bugs */
        /* cut the character ; anywhere in the line, except in the string where it can be,
           so we will check with the quotes so that we know when we are in the string and when we are not. */
        while (*p)
        {
            if (*p == '"')
            {
                gershaim ^= 1;
            }
            if (gershaim == 0 && *p == ';')
            {
                *p = '\0';
                break;
            }
            p++;
        }

        line_num++;

        if (strlen(line) > 80) /* Checking that the row size is correct */
        {
            printf("error. the length of the line is too long - line %d\n", line_num);
            errors++;
        }
        clean_line = skip_spaces(line); /* Skips blank lines or spaces */
        if (clean_line[0] == '\0')
        {
            continue;
        }

        strcpy(temp_line1, clean_line);
        strcpy(temp_line2, clean_line);
        strcpy(temp_line3, clean_line);
        strcpy(temp_line4, clean_line);

        if (label_check(temp_line1, symbols, IC, DC, table_count, &errors, &line_num) == 1)
        { /* Calling the label_check function */
            continue;
        }
        /* else {
         printf("finished label_check check\n");
        }*/

        if (check_SDM(DC, temp_line2, data_words, &data_word_place, sumDataWords, &errors, &line_num) == 1)
        { /* Calling the check_SDM function */
            continue;
        }
        /* else {
         printf("finished check_SDM check\n");
        }*/

        if (check_extern(symbols, table_count, temp_line3, &errors, &line_num) == 1)
        { /* Calling the check_extern function */
            continue;
        }
        /* else {
         printf("finished check_extern check\n");
        }*/

        if (check_instructions(IC, temp_line4, &errors, &line_num) == 1)
        { /* Calling the check_instructions function */
            continue;
        }
        /* else {
         printf("finished check_instructions check\n");

        }*/
    }
    fclose(fp); /* closing the file */

    for (i = 0; i < *table_count; i++)
    { /* update all DATA labels in the table to be the address after IC */
        if (strcmp(symbols[i].type, "DATA") == 0)
        {
            symbols[i].address += *IC;
        }
    }
    *ICF = *IC; /* save it to the second pass */
    if (errors == 0)
    {
        /* If we did not receive any errors, we will print the symbol table to verify correctness,
           print the IC DC to verify correctness and continue to the next step. */
        printf("table_count: %d\n", *table_count);
        printf("instructions table is :\n");
        for (i = 0; i < *table_count; i++)
        {
            printf("name: %s , address: %d , type: %s\n", symbols[i].name, symbols[i].address, symbols[i].type);
        }
        printf("IC is: %d\n", *IC);
        printf("DC is: %d\n", *DC);
    }
    else
    { /* else , we will stop the program and not proceed further. */
        return 1;
    }

    return 0;
}

