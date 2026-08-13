/*----------------------------------------------------------------------------------------------------
 * File Name    : invert.h
 *----------------------------------------------------------------------------------------------------
 * Description  : invert.h is the common header file shared across the entire project.
 *                It contains all the macro definitions, structure declarations, global
 *                variable declarations and function prototypes required by different
 *                source files.
 *
 *                This header provides a common interface for all modules, ensuring
 *                consistency throughout the project and avoiding multiple declarations.
 *
 *                Contents:
 *                  -> ANSI color macros.
 *                  -> SUCCESS and FAILURE macros.
 *                  -> File Linked List structure.
 *                  -> Main Node structure.
 *                  -> Sub Node structure.
 *                  -> Hash Table structure.
 *                  -> Global variable declarations.
 *                  -> Function prototypes for all project modules.
 *---------------------------------------------------------------------------------------------------*/

#ifndef INVERT_H
#define INVERT_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"

#define FAILURE -1
#define SUCCESS 0

extern int database_created ;
extern int database_updated ;

/*Structure for file LL*/
typedef struct files
{
    char filename[25];
    struct files * link;
}filenames_t;


/*Structure for Sub Node*/
typedef struct Sub_Node
{
    int word_count;
    char filename[25];
    struct Sub_Node * link;
}subNode_t;

/*Structure for Main Node*/
typedef struct Main_Node
{
    int file_count;
    char word[20];
    subNode_t * sub_link;
    struct Main_Node * main_link;
}mainNode_t;

/*Structure for hash table*/
typedef struct node
{
    int index;
    mainNode_t *link;
}hash_t;


/* File validation*/
int file_validation(int argc, char *argv[], filenames_t **head);
/*Initialize Hash table*/
void initialize_hash_table(hash_t *table);
/*Insert_at_last*/
int insert_at_last(filenames_t **head, char *str);
/*Find the File*/
int find_file(filenames_t *head, char *str);

/*Operations*/

/*Create Database*/
int create_database(hash_t *hash_table, filenames_t **head);
/*Func for Hash Equation index*/
int hash_index(char a);
/*create main node and sub node*/
mainNode_t *create_Nodes(char word[], filenames_t temp);
/*Create subNode*/
subNode_t *create_subNode(filenames_t temp);
/*if word find in main node search and place in subNode*/
int search_place_subNode(mainNode_t **temp_mainNode, filenames_t temp);
/*int search and place mainNode*/
int search_place_mainNode(hash_t *hash_table, filenames_t *temp, char word_buffer[], int index);

/*Display Database*/
int display_database(hash_t hash_table[]);

/*Search Database*/
int search_database(hash_t hash_table[]);

/*Update Database*/
int update_database(hash_t hash_table[], filenames_t **head_filenames);
/*func for validation of database file*/
int database_file_validation(char file[]);
/*Delete existing node in LL*/
int delete_file_node(filenames_t **head, char *filename);
/*Display function of LL*/
void display_file_list(filenames_t *head);

/*Save Database*/
int save_database(hash_t hash_table[]);

/*Database Empty Check*/
int is_database_empty(hash_t hash_table[]);

#endif