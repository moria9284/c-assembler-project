#include <stdio.h>
#include <string.h>
#include "pre_assembler.h"
#include "first_pass.h"
#include "second_pass.h"

int main(int argc, char *argv[])
{
    const char *as_path;
    char am_path[512];
    char stem[512];
    size_t n, k;

    symbol_table symbols[MAX_SYMBOL];
    int IC = 100, DC = 0, table_count = 0;
    int data_words[256];
    int sumDataWords = 0;
    int ICF = 0;

    /* choose input .as: argv[1] or default */
    if (argc >= 2) {
        as_path = argv[1];
    } else {
        as_path = "file.as";
    }

    /* build am_path from as_path (replace .as with .am, or append if missing) */
    n = strlen(as_path);
    if (n >= 3 && as_path[n-3]=='.' && as_path[n-2]=='a' && as_path[n-1]=='s') {
        k = n - 3; /* strip ".as" */
    } else {
        k = n;     /* no .as suffix; just append */
    }
    if (k >= sizeof(stem)) k = sizeof(stem) - 1;
    memcpy(stem, as_path, k);
    stem[k] = '\0';

    sprintf(am_path, "%s.am", stem);

    /* run passes */
    if (pre_assembler(as_path) != 0) {
        printf("pre assembler failed\n");
        return 1;
    } else {
        printf("pre assembler was successful\n");
    }

    if (first_pass(symbols, &IC, &DC, &table_count, data_words, &sumDataWords, &ICF, am_path) != 0) {
        printf("First pass failed\n");
        return 1;
    } else {
        printf("First pass was successful\n");
    }

    if (second_pass(symbols, &table_count, &DC, data_words, &sumDataWords, &ICF, am_path) != 0) {
        printf("Second pass failed\n");
        return 1;
    } else {
        printf("Second pass was successful\n");
    }

    return 0;
}

