/*----------------------------------------------------------------------------------------------------
 * File Name    : save_database.c
 *----------------------------------------------------------------------------------------------------
 * Description  : save_database.c stores the complete inverted search database
 *                into a user-specified text file.
 *
 *                It traverses the hash table and writes every Main Node and
 *                Sub Node into the database file using a predefined format.
 *                This enables the database to be reconstructed later without
 *                reading the original input files.
 *
 *                Functions / Responsibilities:
 *                  -> Checks database availability.
 *                  -> Accepts the output database filename.
 *                  -> Validates the filename extension.
 *                  -> Traverses the hash table.
 *                  -> Writes database records into the file.
 *                  -> Saves the complete database permanently.
 *---------------------------------------------------------------------------------------------------*/
#include "invert.h"

int save_database(hash_t hash_table[])
{
    if (is_database_empty(hash_table) == SUCCESS)
    {
        printf("\nINFO : FAILURE : Database is Empty.\n");
        return FAILURE;
    }

    char database_file[25];
    int flag = 0;

    do
    {
        if (flag)
        {
            printf("\nINFO : FAILURE : Enter only file with .txt extension\n");
        }

        printf("Enter the Database file name : ");
        scanf("%24s", database_file);

        flag = 1;

    } while (strstr(database_file, ".txt") == NULL);

    FILE *fp = fopen(database_file, "w");

    if (fp == NULL)
    {
        printf("INFO : FAILURE : Unable to open file.\n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        if (hash_table[i].link != NULL)
        {
            mainNode_t *temp_mainNode = hash_table[i].link;

            while (temp_mainNode != NULL)
            {
                fprintf(fp, "#;%d;%s;%d;",i,
                                        temp_mainNode->word,
                                        temp_mainNode->file_count);

                subNode_t *temp_subNode = temp_mainNode->sub_link;

                while (temp_subNode != NULL)
                {
                    fprintf(fp,"%s;%d;",temp_subNode->filename,
                                     temp_subNode->word_count);

                    temp_subNode = temp_subNode->link;
                }

                fprintf(fp, "#\n");

                temp_mainNode = temp_mainNode->main_link;
            }
        }
    }

    fclose(fp);

    return SUCCESS;
}