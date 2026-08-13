/**
 * NAME : Akash Vasu
 * Regd_no: 25048_039
 * Project Name: Inverted Search in c
 * Submission Date: 08/07/2026
 */

/*----------------------------------------------------------------------------------------------------
 * File Name    : main.c
 -----------------------------------------------------------------------------------------------------
 * Description  : main.c is the entry point of the project. It controls the 
 *                complete execution flow by validating the command-line arguments, initializing 
 *                the hash table, displaying the main menu, and invoking the appropriate function 
 *                based on the user's choice. It also maintains the two global flags 
 *                (database_created and database_updated) to prevent invalid operations such as 
 *                creating or updating the database multiple times. This file acts as the controller 
 *                that connects all the modules of the application and provides the user interface through
 *                a menu-driven program.
 *                      -> Functions/Responsibilities
 *                      -> Defines global variables.
 *                      -> Validates command-line arguments.
 *                      -> Initializes the hash table.
 *                      -> Displays the main menu.
 *                      -> Calls Create, Display, Search, Update and Save functions.
 *                      -> Displays success and failure messages.
 *                  -> Terminates the application.
 *----------------------------------------------------------------------------------------------------*/


#include "invert.h"

int database_created = 0;
int database_updated = 0;

int main(int argc, char *argv[])
{
    filenames_t *head_filenames = NULL;

    if (file_validation(argc, argv, &head_filenames) == FAILURE)
    {
        printf(RED"----------------------------------------------------");
        printf("INFO : Error : Insufficient/Invalid Arguments\n");
        printf("Usage : ./a.out <file1.txt> <file2.txt> ...\n");
        printf("----------------------------------------------------"RESET);
        return FAILURE;
    }

    hash_t hash_table[27];
    initialize_hash_table(hash_table);

    int choice;
    printf("\n══════════════════════════════════════════════════════════\n");
    printf("\t!! Welcome to Inverted Search !!\n");
    printf("══════════════════════════════════════════════════════════\n");

    do
    {
        printf("\n");
        printf("\n");
        printf(BLUE "╔══════════════════════════════════════════════╗\n");
        printf("║                 "YELLOW"MAIN MENU"RESET"                    ║\n");
        printf("╠══════════════════════════════════════════════╣\n");
        printf("║  "RESET"1. Create Database                          "BLUE"║\n");
        printf("║  "RESET"2. Display Database                         "BLUE"║\n");
        printf("║  "RESET"3. Search Word                              "BLUE"║\n");
        printf("║  "RESET"4. Update Database                          "BLUE"║\n");
        printf("║  "RESET"5. Save Database                            "BLUE"║\n");
        printf("║  "RESET"6. Exit                                     "BLUE"║\n");
        printf("╚══════════════════════════════════════════════╝\n" RESET);
        printf("Enter your choice : ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("\nINFO : Invalid Input.\n");
            continue;
        }

        switch (choice)
        {
            case 1:

                if (create_database(hash_table, &head_filenames) == SUCCESS)
                {
                    printf("INFO:"GREEN "✅ SUCCESS : Database created successfully.\n" RESET);
                }
                else
                {
                    printf("INFO:"RED "❌ FAILURE : Database already exists.\n" RESET);
                }

                break;

            case 2:

                if (display_database(hash_table) == SUCCESS)
                {
                    printf("\nINFO: "GREEN "✅ SUCCEES : Database Displayed Successfully.\n"RESET);
                }

                break;

            case 3:

                if (search_database(hash_table) == SUCCESS)
                {
                    printf("\nINFO:"GREEN"✅ SUCCESS : Search Successful.\n"RESET);
                }
                else
                {
                    printf("\nINFO:" RED"❌ FAILURE : Word Not Found.\n"RESET);
                }

                break;

            case 4:

                if (update_database(hash_table, &head_filenames) == SUCCESS)
                {
                    printf("\nINFO:"GREEN"✅ SUCCESS : Database Updated Successfully.\n"RESET);
                }
                else
                {
                    printf("\nINFO:"RED"❌ Failure : Database Update Failed.\n"RESET);
                }

                break;

            case 5:

                if (save_database(hash_table) == SUCCESS)
                {
                    printf("\nINFO:"GREEN"✅ SUCCESS : Database Saved Successfully.\n"RESET);
                }
                else
                {
                    printf("\nINFO:"RED"❌ FAILURE : Database Save Failed.\n"RESET);
                }

                break;

            case 6:

                printf(CYAN"\nExiting........\n----*-*-*----\n"RESET);
                break;

            default:

                printf("\nINFO : Invalid Choice.\n");
        }

    } while (choice != 6);

    return SUCCESS;
}

/*
 * PROJECT DESCRIPTION :
 *  The Inverted Search  is a C-based application developed to perform fast and 
 * efficient word searches across multiple text files. It uses a Hash Table for 
 * quick indexing and Linked Lists to store information about the files containing 
 * each word and the number of times it appears. Instead of searching every file 
 * whenever a query is made, the application creates an inverted index that 
 * significantly reduces search time. The project provides features such as creating 
 * the database from input files, displaying the indexed data, searching for specific 
 * words, saving the database to a file, and updating the database from a previously 
 * saved file. It also validates input files, handles duplicate entries, and manages 
 * collisions using linked lists. This project demonstrates the practical application 
 * of data structures, hashing, dynamic memory allocation, and file handling to build 
 * an efficient information retrieval system.
   */