/*----------------------------------------------------------------------------------------------------
 * File Name    : misc_func.c
 *----------------------------------------------------------------------------------------------------
 * Description  : misc_func.c contains all the common utility functions required by the
 *                Inverted Search project. These functions are shared among different
 *                modules to avoid code duplication and improve modularity.
 *
 *                This module performs input file validation, linked list operations,
 *                hash table initialization, node creation, collision handling,
 *                database validation and several helper operations used while
 *                creating and updating the database.
 *
 *                Functions / Responsibilities:
 *                  -> Validates input text files.
 *                  -> Checks duplicate filenames.
 *                  -> Creates and manages the file linked list.
 *                  -> Initializes the hash table.
 *                  -> Calculates hash indices.
 *                  -> Creates Main and Sub Nodes.
 *                  -> Handles hash collisions.
 *                  -> Validates database files.
 *                  -> Deletes indexed filenames from the linked list.
 *                  -> Displays remaining files.
 *                  -> Checks whether the database is empty.
 *---------------------------------------------------------------------------------------------------*/
#include "invert.h"




/*----------------------------------------------------------------------------------------------------
 * Function Name : file_validation()
 *----------------------------------------------------------------------------------------------------
 * Description   : Validates all command-line input files before creating the
 *                 inverted search database. It checks whether the files have
 *                 a valid ".txt" extension, verifies that they exist and are
 *                 not empty, prevents duplicate filenames, and stores all
 *                 valid filenames into a linked list.
 *
 * Parameters    :
 *      argc  -> Number of command-line arguments.
 *      argv  -> Array of command-line arguments.
 *      head  -> Address of the filename linked list.
 *
 * Returns       :
 *      SUCCESS -> At least one valid input file is found.
 *      FAILURE -> No valid files are available.
 *---------------------------------------------------------------------------------------------------*/
int file_validation(int argc, char *argv[], filenames_t **head)
{
    if (argc == 1)
    {
        return FAILURE;
    }

    FILE *fp;

    for (int i = 1; i < argc; i++)
    {
        if (strstr(argv[i], ".txt") != NULL)
        {
            fp = fopen(argv[i], "r");

            if (fp != NULL)
            {
                char ch;

                if ((ch = fgetc(fp)) != EOF)
                {
                    if (find_file(*head, argv[i]) == FAILURE)
                    {
                        if (insert_at_last(head, argv[i]) == SUCCESS)
                        {
                            printf("INFO: File-\"%s\" stored successfully.\n", argv[i]);
                        }
                        else
                        {
                            printf("INFO : FAILURE : Storing File -\"%s\"\n", argv[i]);
                        }
                    }
                    else
                    {
                        printf("INFO : FAILURE : \"%s\" Already Exists.\n", argv[i]);
                    }
                }
                else
                {
                    printf("INFO : FAILURE : %s is Empty.\n", argv[i]);
                }

                fclose(fp);
            }
            else
            {
                printf("INFO : FAILURE : %s does not Exist.\n", argv[i]);
            }
        }
        else
        {
            printf("INFO : FAILURE : %s Invalid Extension.\n", argv[i]);
        }
    }

    if (*head == NULL)
    {
        return FAILURE;
    }
    display_file_list(* head);

    return SUCCESS;
}


/*----------------------------------------------------------------------------------------------------
 * Function Name : insert_at_last()
 *----------------------------------------------------------------------------------------------------
 * Description   : Creates a new filename node and inserts it at the end of
 *                 the filename linked list. This list maintains all valid
 *                 input files provided by the user.
 *
 * Parameters    :
 *      head -> Address of the filename linked list.
 *      str  -> Name of the file to be inserted.
 *
 * Returns       :
 *      SUCCESS -> Node inserted successfully.
 *      FAILURE -> Memory allocation failed.
 *---------------------------------------------------------------------------------------------------*/
int insert_at_last(filenames_t **head, char *str)
{
    filenames_t *new = malloc(sizeof(filenames_t));
    if (new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->filename, str);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    filenames_t *temp = *head;

    while (temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = new;

    return SUCCESS;
}

/*----------------------------------------------------------------------------------------------------
 * Function Name : find_file()
 *----------------------------------------------------------------------------------------------------
 * Description   : Searches the filename linked list to determine whether the
 *                 given filename already exists. This function prevents the
 *                 same file from being indexed multiple times.
 *
 * Parameters    :
 *      head -> Head of the filename linked list.
 *      str  -> Filename to be searched.
 *
 * Returns       :
 *      SUCCESS -> File already exists.
 *      FAILURE -> File not found.
 *---------------------------------------------------------------------------------------------------*/
int find_file(filenames_t *head, char *str)
{
    if (head == NULL)
    {
        return FAILURE;
    }

    filenames_t *temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, str) == 0)
        {
            return SUCCESS;
        }

        temp = temp->link;
    }

    return FAILURE;
}


/*----------------------------------------------------------------------------------------------------
 * Function Name : initialize_hash_table()
 *----------------------------------------------------------------------------------------------------
 * Description   : Initializes all hash table buckets before database creation.
 *                 Each bucket index is assigned and all pointers are initialized
 *                 to NULL to indicate empty buckets.
 *
 * Parameters    :
 *      table -> Hash table array.
 *
 * Returns       :
 *      None.
 *---------------------------------------------------------------------------------------------------*/
void initialize_hash_table(hash_t *table)
{
    for (int i = 0; i < 27; i++)
    {
        table[i].index = i;
        table[i].link = NULL;
    }
}


/*----------------------------------------------------------------------------------------------------
 * Function Name : hash_index()
 *----------------------------------------------------------------------------------------------------
 * Description   : Computes the hash index based on the first character of a
 *                 given word. Alphabetical characters are mapped to indices
 *                 0-25, while all other characters are mapped to index 26.
 *
 * Parameters    :
 *      a -> First character of the word.
 *
 * Returns       :
 *      Integer hash index ranging from 0 to 26.
 *---------------------------------------------------------------------------------------------------*/
int hash_index(char a)
{
    if (a >= 'A' && a <= 'Z')
    {
        return (a - 'A');
    }
    else if (a >= 'a' && a <= 'z')
    {
        return (a - 'a');
    }

    return 26;
}

/*----------------------------------------------------------------------------------------------------
 * Function Name : create_Nodes()
 *----------------------------------------------------------------------------------------------------
 * Description   : Creates both a Main Node and its corresponding first
 *                 Sub Node for a newly encountered word. The Main Node stores
 *                 the word and file count, while the Sub Node stores the
 *                 filename and word occurrence count.
 *
 * Parameters    :
 *      word -> Word to be inserted.
 *      temp -> Filename structure containing the source file.
 *
 * Returns       :
 *      Address of the newly created Main Node.
 *      NULL if memory allocation fails.
 *---------------------------------------------------------------------------------------------------*/
mainNode_t *create_Nodes(char word[], filenames_t temp)
{
    subNode_t *subNode = malloc(sizeof(subNode_t));

    if (subNode == NULL)
    {
        return NULL;
    }

    subNode->word_count = 1;
    strcpy(subNode->filename, temp.filename);
    subNode->link = NULL;

    mainNode_t *mainNode = malloc(sizeof(mainNode_t));

    if (mainNode == NULL)
    {
        free(subNode);
        return NULL;
    }

    mainNode->file_count = 1;
    strcpy(mainNode->word, word);
    mainNode->sub_link = subNode;
    mainNode->main_link = NULL;

    return mainNode;
}

/*----------------------------------------------------------------------------------------------------
 * Function Name : create_subNode()
 *----------------------------------------------------------------------------------------------------
 * Description   : Creates a new Sub Node whenever an existing word is found
 *                 in a different file. The Sub Node stores the filename and
 *                 initializes its word count.
 *
 * Parameters    :
 *      temp -> Filename structure.
 *
 * Returns       :
 *      Address of the newly created Sub Node.
 *      NULL if memory allocation fails.
 *---------------------------------------------------------------------------------------------------*/
subNode_t *create_subNode(filenames_t temp)
{
    subNode_t *subNode = malloc(sizeof(subNode_t));

    if (subNode == NULL)
    {
        return NULL;
    }

    subNode->word_count = 1;
    strcpy(subNode->filename, temp.filename);
    subNode->link = NULL;

    return subNode;
}

/*----------------------------------------------------------------------------------------------------
 * Function Name : search_place_subNode()
 *----------------------------------------------------------------------------------------------------
 * Description   : Searches the Sub Node list of an existing Main Node to
 *                 determine whether the current filename already exists.
 *                 If found, the word count is incremented. Otherwise, a new
 *                 Sub Node is created and appended to the list.
 *
 * Parameters    :
 *      temp_mainNode -> Address of the Main Node.
 *      temp          -> Filename structure.
 *
 * Returns       :
 *      SUCCESS -> Operation completed successfully.
 *      FAILURE -> Memory allocation failed.
 *---------------------------------------------------------------------------------------------------*/
int search_place_subNode(mainNode_t **temp_mainNode, filenames_t temp)
{
    subNode_t *temp_subNode = (*temp_mainNode)->sub_link;
    subNode_t *prev_subNode = NULL;

    while (temp_subNode != NULL)
    {
        if (strcmp(temp_subNode->filename, temp.filename) == 0)
        {
            temp_subNode->word_count++;
            return SUCCESS;
        }

        prev_subNode = temp_subNode;
        temp_subNode = temp_subNode->link;
    }

    prev_subNode->link = create_subNode(temp);

    if (prev_subNode->link == NULL)
    {
        return FAILURE;
    }

    (*temp_mainNode)->file_count++;

    return SUCCESS;
}


/*----------------------------------------------------------------------------------------------------
 * Function Name : search_place_mainNode()
 *----------------------------------------------------------------------------------------------------
 * Description   : Traverses the Main Node list of a particular hash bucket to
 *                 search for the given word. If the word exists, the function
 *                 updates its Sub Node list. Otherwise, it creates a new Main
 *                 Node and inserts it at the end of the bucket. This function
 *                 also handles hash collisions using linked lists.
 *
 * Parameters    :
 *      hash_table  -> Hash table array.
 *      temp        -> Current filename node.
 *      word_buffer -> Word extracted from the file.
 *      index       -> Hash index.
 *
 * Returns       :
 *      SUCCESS -> Word inserted or updated successfully.
 *      FAILURE -> Memory allocation failed.
 *---------------------------------------------------------------------------------------------------*/
int search_place_mainNode(hash_t *hash_table, filenames_t *temp, char word_buffer[], int index)
{
    mainNode_t *temp_mainNode = hash_table[index].link;
    mainNode_t *prev_mainNode = NULL;

    while (temp_mainNode != NULL)
    {
        if (strcmp(temp_mainNode->word, word_buffer) == 0)
        {
            return search_place_subNode(&temp_mainNode, *temp);
        }

        prev_mainNode = temp_mainNode;
        temp_mainNode = temp_mainNode->main_link;
    }

    prev_mainNode->main_link = create_Nodes(word_buffer, *temp);

    if (prev_mainNode->main_link == NULL)
    {
        printf("Error: word %s's database is not created.\n", word_buffer);
        return FAILURE;
    }

    return SUCCESS;
}

/*----------------------------------------------------------------------------------------------------
 * Function Name : database_file_validation()
 *----------------------------------------------------------------------------------------------------
 * Description   : Validates the database file before restoring it into memory.
 *                 The function checks whether the file exists, verifies the
 *                 ".txt" extension, and confirms that the file follows the
 *                 required database format by checking its starting and ending
 *                 delimiters.
 *
 * Parameters    :
 *      file -> Database filename.
 *
 * Returns       :
 *      SUCCESS -> Valid database file.
 *      FAILURE -> Invalid database file.
 *---------------------------------------------------------------------------------------------------*/
int database_file_validation(char file[])
{
    if (strstr(file, ".txt") == NULL)
    {
        printf("\nINFO: "YELLOW"Error: Enter file with \".txt\" extension\n"RESET);
        return FAILURE;
    }

    FILE *fp = fopen(file, "r");

    if (fp == NULL)
    {
        printf("\nINFO: FAILURE : File %s doesn't Exist !!\n", file);
        return FAILURE;
    }

    char first = fgetc(fp);

    fseek(fp, -1, SEEK_END);
    char last = fgetc(fp);

    if (first != '#' && last != '#')
    {
        printf("\nINFO: "RED"FAILURE: Given file %s is not a database file\n"RESET, file);
        fclose(fp);
        return FAILURE;
    }

    fclose(fp);

    return SUCCESS;
}


/*----------------------------------------------------------------------------------------------------
 * Function Name : delete_file_node()
 *----------------------------------------------------------------------------------------------------
 * Description   : Removes a filename node from the linked list after it has
 *                 been successfully restored from the saved database. This
 *                 prevents duplicate indexing during subsequent database
 *                 creation.
 *
 * Parameters    :
 *      head     -> Address of the filename linked list.
 *      filename -> Filename to be deleted.
 *
 * Returns       :
 *      SUCCESS -> Node deleted successfully.
 *      FAILURE -> Filename not found.
 *---------------------------------------------------------------------------------------------------*/
int delete_file_node(filenames_t **head, char *filename)
{
    if (*head == NULL)
    {
        return FAILURE;
    }

    filenames_t *temp = *head;
    filenames_t *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            if (prev == NULL)
            {
                *head = temp->link;
            }
            else
            {
                prev->link = temp->link;
            }

            free(temp);
            return SUCCESS;
        }

        prev = temp;
        temp = temp->link;
    }

    return FAILURE;
}


/* Display Linked List */
void display_file_list(filenames_t *head)
{
    if (head == NULL)
    {
        printf("\nNo files remaining in the list.\n");
        return;
    }

    printf("\nRemaining files in linked list:\n");

    while (head != NULL)
    {
        printf("%s", head->filename);

        if (head->link != NULL)
        {
            printf(" --> ");
        }

        head = head->link;
    }

    printf(" --> NULL\n");
}


/*----------------------------------------------------------------------------------------------------
 * Function Name : is_database_empty()
 *----------------------------------------------------------------------------------------------------
 * Description   : Checks whether the hash table contains any indexed data.
 *                 The function traverses all hash table buckets and determines
 *                 whether at least one Main Node exists.
 *
 * Parameters    :
 *      hash_table -> Hash table array.
 *
 * Returns       :
 *      SUCCESS -> Database is empty.
 *      FAILURE -> Database contains indexed data.
 *---------------------------------------------------------------------------------------------------*/
int is_database_empty(hash_t hash_table[])
{
    for (int i = 0; i < 27; i++)
    {
        if (hash_table[i].link != NULL)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}