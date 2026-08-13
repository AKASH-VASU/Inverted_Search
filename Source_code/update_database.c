/*----------------------------------------------------------------------------------------------------
 * File Name    : update_database.c
 *----------------------------------------------------------------------------------------------------
 * Description  : update_database.c restores a previously saved inverted search
 *                database into memory.
 *
 *                It validates the database file, reads each record, extracts
 *                the stored information using tokenization, recreates the Main
 *                Nodes and Sub Nodes, and inserts them into the corresponding
 *                hash table buckets.
 *
 *                During reconstruction, filenames already present in the
 *                database are removed from the file linked list to prevent
 *                duplicate indexing.
 *
 *                Functions / Responsibilities:
 *                  -> Prevents multiple database updates.
 *                  -> Validates the database file.
 *                  -> Reads database records.
 *                  -> Parses each record.
 *                  -> Reconstructs Main Nodes.
 *                  -> Reconstructs Sub Nodes.
 *                  -> Rebuilds the hash table.
 *                  -> Updates the linked list.
 *                  -> Restores the complete database.
 *---------------------------------------------------------------------------------------------------*/

#include "invert.h"

int update_database(hash_t hash_table[], filenames_t **head_filenames)
{
    if (database_created)
    {
        printf("\nINFO : "YELLOW"FAILURE : Database is already created. Update is not allowed.\n"RESET);
        return FAILURE;
    }

    if (database_updated)
    {
        printf("\n"YELLOW"INFO : FAILURE : Database is already updated.\n"RESET);
        return FAILURE;
    }

    char database_filename[25];

    do
    {
        printf("\nEnter the Database file name : ");
        scanf("%24s", database_filename);

    } while (database_file_validation(database_filename) == FAILURE);

    FILE *fp = fopen(database_filename, "r");

    if (fp == NULL)
    {
        printf("INFO : FAILURE : Given Database file doesn't exist!!\n");
        return FAILURE;
    }

    char line[500];

    while (fgets(line, sizeof(line), fp))
    {
        char *token;

        token = strtok(line, ";");

        if (token == NULL || token[0] != '#')
        {
            continue;
        }

        token = strtok(NULL, ";");
        int index = atoi(token);

        token = strtok(NULL, ";");
        char word[20];
        strcpy(word, token);

        token = strtok(NULL, ";");
        int file_count = atoi(token);

        token = strtok(NULL, ";");

        filenames_t temp_file;
        strcpy(temp_file.filename, token);

        token = strtok(NULL, ";");
        int word_count = atoi(token);

        mainNode_t *new_main = create_Nodes(word, temp_file);

        if (new_main == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        new_main->file_count = file_count;
        new_main->sub_link->word_count = word_count;

        delete_file_node(head_filenames, temp_file.filename);

        subNode_t *last_sub = new_main->sub_link;

        for (int i = 1; i < file_count; i++)
        {
            token = strtok(NULL, ";");

            filenames_t temp;
            strcpy(temp.filename, token);

            token = strtok(NULL, ";");
            int count = atoi(token);

            subNode_t *new_sub = create_subNode(temp);

            if (new_sub == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            new_sub->word_count = count;

            last_sub->link = new_sub;
            last_sub = new_sub;

            delete_file_node(head_filenames, temp.filename);
        }

        if (hash_table[index].link == NULL)
        {
            hash_table[index].link = new_main;
        }
        else
        {
            mainNode_t *temp_main = hash_table[index].link;

            while (temp_main->main_link != NULL)
            {
                temp_main = temp_main->main_link;
            }

            temp_main->main_link = new_main;
        }
    }

    fclose(fp);

    database_updated = 1;
    display_file_list(*head_filenames);

    return SUCCESS;
}