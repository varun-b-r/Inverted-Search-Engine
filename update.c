#include "inverted.h"

int update_database(hash *HT, F_node **head)
{
    printf(PURPLE "\n========================================\n" RESET);
    printf(PURPLE "             UPDATE DATABASE\n" RESET);
    printf(PURPLE "========================================\n" RESET);

    // Store the filename entered by the user.
    char new_file[100];

    // get the new file name
    printf(YELLOW "\nEnter the file name to update: " RESET);

    scanf("%99s", new_file);

    // Check whether the filename already exists in the filename linked list.
    if (check_duplicates(*head, new_file) == SUCCESS)
    {
        printf(RED "\n✗ Error: File already exists!\n" RESET);
        return FAILURE;
    }
    // Open the new input file in read mode.

    FILE *fp = fopen(new_file, "r");

    if (fp == NULL)
    {
        printf(RED "\n✗ Error: Unable to open the file!\n" RESET);
        return FAILURE;
    }

    // Check whether the input file is empty.
    if (fgetc(fp) == EOF)
    {
        printf(YELLOW "\n⚠ Warning: The file is empty!\n" RESET);
        fclose(fp);
        return FAILURE;
    }
    // Move the file pointer back to the beginning of the file.
    /*
    fgetc() reads one character to check whether the file is empty.
    rewind() moves the file pointer back to the beginning so that no file content is skipped during processing.
    */
    rewind(fp);

    // Insert the new filename into the filename linked list.
    if (insert_last(head, new_file) == FAILURE)
    {
        printf(RED "\n✗ Error: Failed to insert filename!\n" RESET);
        fclose(fp);
        return FAILURE;
    }

    char word[50];

    // Read each word from the new file.
    while (fscanf(fp, "%49s", word) == 1)
    {
        // Calculate the hash index for the current word.
        int index = get_index(word);

        // Insert the word or update its existing occurrence count.
        add_word_to_data_base(word, new_file, &HT[index].H_link);
    }
    fclose(fp);

    printf(GREEN "\n✓ DATABASE UPDATED SUCCESSFULLY!\n" RESET);
    printf(CYAN "New file added to the database.\n" RESET);
    printf(WHITE "----------------------------------------\n" RESET);

    return SUCCESS;
}
