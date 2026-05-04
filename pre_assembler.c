#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MACROS 100
#define INITIAL_CAPACITY 4

int pre_assembler(const char *as_path)
{
    int errors = 0; /* a follow-up variable that summed up the errors for us */
    char mcro_name[30];
    char temp_line[256];
    int macro_count = 0;      /* count how many buildings we used. */
    char line[256];

    /* a structure where we will store the macro and everything in it every time we find a macro */
    typedef struct
    {
        char name[30];
        char **lines;   /* pointer to an array of string pointers */
        int line_count; /* how many lines have we already saved */
        int capacity;   /* how many rows can be saved right now */
    } Macro;

    Macro macros[MAX_MACROS]; /* an array of buildings */

    /* --- variables hoisted for C90 --- */
    const char *input_name = as_path;   /* open assembly file for reading */
    char out_name[256];
    FILE *fp;
    FILE *outFile;
    char *token;
    char *trimmed;
    char *mcro_word;
    char *copy;
    int i, j;
    int found_macro;
    char original_line[256];

    /* derive output file name from input: replace .as -> .am (same stem) */
    {
        size_t n = strlen(input_name);
        size_t k = (n >= 3 && input_name[n-3]=='.' && input_name[n-2]=='a' && input_name[n-1]=='s') ? (n-3) : n;
        if (k > sizeof(out_name) - 4) k = sizeof(out_name) - 4;
        memcpy(out_name, input_name, k);
        out_name[k] = '\0';
        strcat(out_name, ".am");
    }

    fp = fopen(input_name, "r");
    if (fp == NULL)                   /* problem opening the file */
    {
        printf("error. the file is not open");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {                                          /* called row row. */
        token = strtok(line, "\t\n\r ");       /* we'll take out one word at a time. */
        if (token == NULL)
        {
            continue;
        }
        if (strcmp(token, "mcro") == 0)
        {                                    /* we found a row where the first field is a macro */
            token = strtok(NULL, "\t\n\r "); /* extracts the macro name from the line */
            if (token != NULL)
            { /* checking whether the macro name is a command or instruction name */
                if (strcmp(token, ".entry") == 0 || strcmp(token, ".extern") == 0 || strcmp(token, ".data") == 0 ||
                    strcmp(token, ".mat") == 0 || strcmp(token, ".string") == 0 || strcmp(token, "mov") == 0 || strcmp(token, "cmp") == 0 ||
                    strcmp(token, "add") == 0 || strcmp(token, "sub") == 0 || strcmp(token, "not") == 0 || strcmp(token, "clr") == 0 ||
                    strcmp(token, "lea") == 0 ||
                    strcmp(token, "inc") == 0 || strcmp(token, "dec") == 0 || strcmp(token, "jmp") == 0 || strcmp(token, "bne") == 0 ||
                    strcmp(token, "red") == 0 || strcmp(token, "prn") == 0 || strcmp(token, "jsr") == 0 || strcmp(token, "rts") == 0 ||
                    strcmp(token, "stop") == 0) /* Checking that the macro name is correct */
                {
                    /* if it does, we will skip with the loop until we reach the end of the macro and from there we will continue scanning. */
                    errors++;
                    while (fgets(line, sizeof(line), fp) != NULL)
                    {
                        token = strtok(line, "\t\n\r ");
                        if (token == NULL)
                        {
                            continue;
                        }
                        if (strcmp(token, "mcroend") == 0)
                        {
                            token = strtok(NULL, "\t\n\r ");
                            if (token != NULL)
                            {
                                errors++;
                            }

                            break;
                        }
                    }
                }
                else /* if everything went well */
                {
                    strcpy(mcro_name, token);        /* we will store the macro name in a variable before checking if there is anything else after it. */
                    token = strtok(NULL, "\t\n\r "); /* checking that there are no extra characters in the macro definition line */
                    if (token != NULL)
                    {
                        errors++;
                    }

                    /* a new pointer to one of the structures from the array */
                    {
                        Macro *m = &macros[macro_count++];
                        strcpy(m->name, mcro_name);                           /* put the macro name */
                        m->lines = malloc(INITIAL_CAPACITY * sizeof(char *)); /* an array in which we will store the macro lines */
                        m->line_count = 0;                                    /* how many lines have I saved */
                        m->capacity = INITIAL_CAPACITY;

                        while (fgets(line, sizeof(line), fp) != NULL)
                        { /* goes line by line within the macro and copies it to my array */
                            strcpy(temp_line, line);
                            line[strcspn(line, "\n")] = '\0'; /* */

                            token = strtok(temp_line, "\t\n\r ");
                            if (token == NULL)
                            {
                                continue;
                            }
                            else if (strcmp(token, "mcroend") == 0)
                            { /* if I have reached the end of the macro, get out of here. */
                                token = strtok(NULL, "\t\n\r ");
                                if (token != NULL)
                                {
                                    errors++;
                                }
                                break;
                            }

                            if (m->line_count == m->capacity)
                            {                     /* if I have already reached the size of the rows I have allocated */
                                char **tmp_lines;  /* C90: declare, then assign */
                                m->capacity *= 2; /* double the size of my lines. */
                                tmp_lines = (char **)realloc(m->lines, m->capacity * sizeof(char *));
                                if (tmp_lines == NULL)
                                { /* if there is not enough space, we will report an error. */
                                    printf("error. no  enoght place");
                                    return 1;
                                }
                                m->lines = tmp_lines;
                            }
                            copy = (char *)malloc(strlen(line) + 1); /* a pointer is allocated in memory. */
                            strcpy(copy, line);                      /* we will copy our line to the pointer */
                            m->lines[m->line_count] = copy;          /* we will copy what is in the pointer into our array. */
                            m->line_count++;
                        }
                    }
                }
            }
            else
            { /* If we didn't get any words after the macro, it's an error because the macro doesn't have a name. */
                printf("error there is no mcro name");
                while (fgets(line, sizeof(line), fp) != NULL)
                { /* We will go line by line and skip everything until we reach the end of the macro and from there we will continue scanning. */
                    token = strtok(line, "\t\n\r ");
                    if (token == NULL)
                    {
                        continue;
                    }
                    if (strcmp(token, "mcroend") == 0)
                    {
                        token = strtok(NULL, "\t\n\r ");
                        if (token != NULL)
                        {
                            errors++;
                        }

                        break;
                    }
                }
                errors++; /* report a macro error */
            }
        }
    }

    fclose(fp); /* closing a file */

    /* Macro deployment */

    fp = fopen(input_name, "r"); /* opening a file for reading */
    if (fp == NULL)
    {
        printf("error. the file is not open");
        return 1;
    }
    outFile = fopen(out_name, "w"); /* Opening a new file for writing */
    if (outFile == NULL)
    {
        printf("error. the file is not open");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    { /* Let's start with retirement */
        found_macro = 0; /* Declares that at the moment I have not found any macros */
        strcpy(original_line, line);
        trimmed = original_line;
        while (*trimmed == ' ' || *trimmed == '\t') /* Skip spaces and tabs */
        {
            trimmed++;
        }
        if (*trimmed == '\n' || *trimmed == '\0')
        {
            continue; /* Skips a blank line */
        }

        token = strtok(line, "\t\n\r ");

        if (strcmp(token, "mcro") == 0) /* Here we skip all the macros so as not to write them to the new file. */
        {                               /* If the current row contains a macro */
            while (fgets(line, sizeof(line), fp))
            { /* We'll skip it, we don't want to copy it. */
                token = strtok(line, "\t\n\r ");
                if (token == NULL)
                {
                    continue;
                }
                if (strcmp(token, "mcroend") == 0)
                {
                    break;
                }
            }
            continue;
        }

        mcro_word = strtok(line, "\t\n\r "); /* We will extract the word from each line. */
        for (i = 0; i < macro_count; i++)
        {
            if (strcmp(macros[i].name, mcro_word) == 0) /* If we found a line that has the name of a macro */
            {                                           /* We will compare it to all the macro names we saved in the array. */
                found_macro = 1;                        /* If we do find it, we will announce it. */
                for (j = 0; j < macros[i].line_count; j++)
                {
                    fprintf(outFile, "%s\n", macros[i].lines[j]); /* And copy all the macro lines to the same line */
                }
            }
        }
        if (!found_macro)
        {                                            /* If the flag tells us that we did not declare, it probably was not a macro and we did not copy anything */
            fprintf(outFile, "%s\n", original_line); /* Therefore, we will copy the line as it is to our file. */
        }
    }
    fclose(fp);      /* Closing the file */
    fclose(outFile); /* Closing the file */
    printf("Finished creating %s\n", out_name);
    if (errors > 0)
    { /* If there were problems with this file or errors, we will not be able to proceed to the next step. */
        return 1;
    }

    return 0;
}

