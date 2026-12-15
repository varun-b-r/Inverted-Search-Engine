/*

Documentation

Name        : Varun B R
Student id  : 26018_040
Batch id    : 26018D
Start Date  : 30/11/2026
End date    : 11/12/2026

Description : The Inverted Search project is a menu-driven C application that creates an inverted index from multiple input text files
				using a hash table and linked lists. It supports database creation, display, word searching, database updating, and
				saving the indexed data into a backup file.

main()                  :-> Handles command-line arguments and initializes the hash table.
						 -> Validates the input filenames and builds the filename linked list.
						 -> Displays the menu and controls the execution of database operations.
						 -> Releases allocated memory when the user selects Exit.

validate_files()        :-> Validates the filenames supplied through command-line arguments.
						 -> Checks for duplicate filenames and creates filename nodes.
						 -> Maintains the linked list of valid input filenames.

create_database()       :-> Creates the inverted index by reading words from the input files.
						 -> Passes each extracted word and its corresponding filename for database insertion.
						 -> Updates the existing database with word occurrences.

get_index()             :-> Calculates the hash index using the first character of a word.
						 -> Determines the appropriate hash table entry for storing or searching a word.

add_word_to_database()  :-> Inserts words into the inverted index by checking the corresponding hash table entry.
						 -> Increments the word count when an existing word occurs in the same file.
						 -> Creates new main nodes or sub nodes when required.

create_new_fnode()      :-> Dynamically allocates and initializes a filename node.
						 -> Maintains the linked list of input filenames.

create_main_node()      :-> Dynamically allocates and initializes a main node for a unique word.
						 -> Maintains the linked list of indexed words in a hash table entry.

create_sub_node()       :-> Dynamically allocates and initializes a sub node.
						 -> Stores the filename and occurrence count associated with an indexed word.

display_database()      :-> Traverses all 27 hash table entries and their linked lists.
						 -> Displays the hash index, indexed words, filenames, and corresponding word counts.

search_database()       :-> Searches for a user-entered word in the inverted index.
						 -> Calculates the hash index and checks for the matching word.
						 -> Displays the filenames containing the word and its occurrence count.

update_database()       :-> Adds a new text file to the existing inverted index.
						 -> Validates the filename, checks for duplicates, and verifies file availability.
						 -> Updates the database with the words from the new file.

save_database()         :-> Saves the current inverted index into a backup text file.
						 -> Writes hash indexes, indexed words, filenames, and their occurrence counts.

free_database()         :-> Traverses the hash table and releases all allocated main nodes and sub nodes.
						 -> Frees the dynamically allocated memory used by the inverted index.

free_filename_list()    :-> Traverses the filename linked list and releases all allocated filename nodes.
						 -> Prevents memory leaks by freeing the input filename list.

*/

#include "inverted.h"

int main(int argc, char *argv[])
{
	// Check whether input filenames are provided through command-line arguments.
	if (argc < 2)
	{
		printf(RED "\n✗ Error: No input files provided!\n" RESET);
		printf(YELLOW "Usage: ./a.out file1.txt file2.txt\n" RESET);
		return FAILURE;
	}

	// Initialize the filename linked list and hash table.
	F_node *head = NULL;
	hash HT[27];

	// Initialize all 27 hash-table entries with their index and NULL links.
	hash_update(HT);

	// Validate the input files and insert valid filenames into the linked list.
	validate_files(argc, argv, &head);

	int option;

	// Flag to prevent database creation more than once.
	int database_created = 0; // database is not created
	do
	{
		printf(PURPLE "\n========================================\n" RESET);
		printf(PURPLE "       INVERTED SEARCH PROJECT\n" RESET);
		printf(PURPLE "========================================\n" RESET);

		printf(CYAN "\nSelect your operation:\n" RESET);

		printf(CYAN "[1] Create Database\n" RESET);
		printf(CYAN "[2] Display Database\n" RESET);
		printf(CYAN "[3] Save Database\n" RESET);
		printf(CYAN "[4] Search Database\n" RESET);
		printf(CYAN "[5] Update Database\n" RESET);
		printf(RED "[6] Exit\n" RESET);

		printf(WHITE "\nEnter your choice: " RESET);

		// Check whether the user entered a valid integer menu choice.
		if (scanf("%d", &option) != 1)
		{
			printf(RED "\n✗ Invalid input! Please enter a number.\n" RESET);

			while (getchar() != '\n');

			continue;
		}

		switch (option)
		{
			// Create the database only if it has not already been created.
		case 1:
			if (database_created == 0)
			{
				if (create_database(HT, head) == SUCCESS)
				{
					database_created = 1;
				}
			}
			else
			{
				printf(RED "\n✗ Database already created!\n" RESET);
				printf(YELLOW "You cannot create the database again.\n" RESET);
			}
			break;

		case 2:
			display_database(HT);
			break;

		case 3:
			save_database(HT);
			break;

		case 4:
			search_database(HT);
			break;

		case 5:
			update_database(HT, &head);
			break;

			// Display the exit message and terminate the application.
		case 6:
			printf(GREEN "\n✓ Thank you for using Inverted Search!\n" RESET);
			printf(PURPLE "Exiting the application...\n" RESET);
			exit(0);
			break;

		default:
			printf(RED "\n✗ Invalid choice! Please select between 1 and 6.\n" RESET);
		}
	} while (option != 6);

	return 0;
}
