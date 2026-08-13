/*----------------------------------------------------------------------------------------------------
 * File Name    : display_database.c
 *----------------------------------------------------------------------------------------------------
 * Description  : display_database.c is responsible for displaying the complete
 *                contents of the inverted search database.
 *
 *                It traverses every bucket of the hash table and prints each
 *                indexed word along with its associated filenames and occurrence
 *                count in a structured tabular format.
 *
 *                Before displaying the database, it verifies whether the
 *                database has been created or updated successfully.
 *
 *                Functions / Responsibilities:
 *                  -> Checks database availability.
 *                  -> Traverses all hash table buckets.
 *                  -> Traverses Main Nodes.
 *                  -> Traverses Sub Nodes.
 *                  -> Displays the complete database in tabular format.
 *---------------------------------------------------------------------------------------------------*/
#include "invert.h"

int display_database(hash_t hash_table[])
{
    if (is_database_empty(hash_table) == SUCCESS)
    {
        printf("\n");
        printf(RED "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
        printf(" INFO: ERROR : No database found.\n");
        printf(" INFO: Please create a database or update one first.\n");
        printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n" RESET);
        return FAILURE;
    }

    printf("\n");

    printf("+-------+----------------------+------------+---------------------------+------------+\n");
    printf("| Index | Word                 | File Count | File Name                 | Word Count |\n");
    printf("+-------+----------------------+------------+---------------------------+------------+\n");

    for (int i = 0; i < 27; i++)
    {
        if (hash_table[i].link != NULL)
        {
            mainNode_t *temp_mainNode = hash_table[i].link;

            while (temp_mainNode != NULL)
            {
                subNode_t *temp_subNode = temp_mainNode->sub_link;

                printf("| %-5d | %-20s | %-10d | %-25s | %-10d |\n",i,
                                                                    temp_mainNode->word,
                                                                    temp_mainNode->file_count,
                                                                    temp_subNode->filename,
                                                                    temp_subNode->word_count);

                temp_subNode = temp_subNode->link;

                while (temp_subNode != NULL)
                {
                    printf("| %-5s | %-20s | %-10s | %-25s | %-10d |\n","","","",
                                                                        temp_subNode->filename,
                                                                        temp_subNode->word_count);

                    temp_subNode = temp_subNode->link;
                }

                printf("+-------+----------------------+------------+---------------------------+------------+\n");

                temp_mainNode = temp_mainNode->main_link;
            }
        }
    }

    return SUCCESS;
}