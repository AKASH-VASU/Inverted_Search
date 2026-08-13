/*----------------------------------------------------------------------------------------------------
 * File Name    : search_database.c
 *----------------------------------------------------------------------------------------------------
 * Description  : search_database.c performs efficient word searching using the
 *                inverted index created in the hash table.
 *
 *                The entered word is converted into a hash index, allowing the
 *                program to directly access the corresponding bucket instead of
 *                searching the complete database.
 *
 *                If the word exists, all filenames containing the word and their
 *                occurrence counts are displayed.
 *
 *                Functions / Responsibilities:
 *                  -> Accepts the search word from the user.
 *                  -> Calculates the hash index.
 *                  -> Traverses the required hash bucket.
 *                  -> Searches the Main Node list.
 *                  -> Displays matching filenames and word counts.
 *                  -> Reports if the word is not found.
 *---------------------------------------------------------------------------------------------------*/
#include "invert.h"

int search_database(hash_t hash_table[])
{
    if (is_database_empty(hash_table) == SUCCESS)
    {
        printf("\nINFO : FAILURE : Database is Empty.\n");
        return FAILURE;
    }

    char word[20];

    printf("Enter the word to search : ");
    scanf("%19s", word);

    int index = hash_index(word[0]);

    if (hash_table[index].link == NULL)
    {
        return FAILURE;
    }

    mainNode_t *temp_mainNode = hash_table[index].link;

    while (temp_mainNode != NULL)
    {
        if (strcmp(temp_mainNode->word, word) == 0)
        {
            printf("\n");

            printf("+-------+----------------------+------------+---------------------------+------------+\n");
            printf("| Index | Word                 | File Count | File Name                 | Word Count |\n");
            printf("+-------+----------------------+------------+---------------------------+------------+\n");

            subNode_t *temp_subNode = temp_mainNode->sub_link;

            printf("| %-5d | %-20s | %-10d | %-25s | %-10d |\n",index,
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

            return SUCCESS;
        }

        temp_mainNode = temp_mainNode->main_link;
    }

    return FAILURE;
}