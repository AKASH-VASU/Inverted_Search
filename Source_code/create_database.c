/*----------------------------------------------------------------------------------------------------
 * File Name    : create_database.c
 *----------------------------------------------------------------------------------------------------
 * Description  : create_database.c is responsible for building the complete inverted
 *                search database from the input text files.
 *
 *                It reads every valid file word by word, computes the corresponding
 *                hash index and stores the word in the appropriate bucket of the
 *                hash table. If the word already exists, the module updates the
 *                existing node instead of creating duplicate entries.
 *
 *                Collision handling is performed using linked lists, allowing
 *                multiple words mapped to the same hash bucket to be stored
 *                efficiently.
 *
 *                Functions / Responsibilities:
 *                  -> Prevents duplicate database creation.
 *                  -> Reads all validated text files.
 *                  -> Extracts every word from the files.
 *                  -> Calculates hash indices.
 *                  -> Creates Main and Sub Nodes.
 *                  -> Updates word occurrence count.
 *                  -> Handles hash collisions.
 *                  -> Builds the complete inverted database.
 *---------------------------------------------------------------------------------------------------*/
#include "invert.h"

int create_database(hash_t *hash_table, filenames_t **head)
{
    if (database_created)
    {
        printf("\nINFO : FAILURE : Database is already created.\n");
        return FAILURE;
    }


    filenames_t *temp = *head;
    FILE *fp;

    while (temp != NULL)
    {
        char word_buffer[20];

        fp = fopen(temp->filename, "r");

        if (fp == NULL)
        {
            printf("INFO: FAILURE : File %s is not present\n", temp->filename);
            temp = temp->link;
            continue;
        }

        while (fscanf(fp, "%s", word_buffer) == 1)
        {
            int index = hash_index(word_buffer[0]);

            if (hash_table[index].link == NULL)
            {
                hash_table[index].link = create_Nodes(word_buffer, *temp);

                if (hash_table[index].link == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
            else
            {
                if (search_place_mainNode(hash_table, temp, word_buffer, index) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
        }

        printf("INFO: %s data base is created successfully.\n", temp->filename);

        fclose(fp);

        temp = temp->link;
    }

    database_created = 1;

    return SUCCESS;
}