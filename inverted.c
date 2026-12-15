#include "inverted.h"

/* Function definitions */
void hash_update(hash *HT)
{
    int i;
    for (i = 0; i < 27; i++)
    {
        HT[i].index = i;
        HT[i].H_link = NULL;
    }
}
F_node *new_create(char argv[])
{
    F_node *new = malloc(sizeof(F_node));
    if (new == NULL)
    {
        printf(RED "\n✗ Memory allocation failed while creating file node!\n" RESET);
        return NULL;
    }
    new->link = NULL;
    strcpy(new->f_name, argv);
    return new;
}

void validate_files(int agrc, char *argv[], F_node **head)
{
    int i;

    for (i = 1; i < agrc; i++)
    {
        // Check whether the filename is already present in the linked list.
        if (check_duplicates(*head, argv[i]) == SUCCESS)
        {
            printf(RED "\n✗ Duplicate file name: %s\n" RESET, argv[i]);
            continue;
        }

        // Open the file
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf(RED "\n✗ Unable to open file: %s\n" RESET, argv[i]);
            continue;
        }

        // Check whether the input file is empty.
        if (fgetc(fp) == EOF)
        {
            printf(YELLOW "\n⚠ Empty file: %s\n" RESET, argv[i]);
            fclose(fp);
            continue;
        }
        fclose(fp);

        // Insert the validated filename into the linked list.
        if (insert_last(head, argv[i]) == FAILURE)
        {
            printf(RED "\n✗ Memory allocation failed for: %s\n" RESET, argv[i]);
            continue;
        }

        printf(GREEN "\n✓ Successfully inserted: %s\n" RESET, argv[i]);
    }
}
int insert_last(F_node **head, char *f_name)
{
    F_node *new = malloc(sizeof(F_node));
    if (new == NULL)
    {
        printf(RED "\n✗ Memory allocation failed!\n" RESET);
        return FAILURE;
    }
    strcpy(new->f_name, f_name);
    new->link = NULL;
    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    F_node *temp = *head;
    while (temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = new;
    return SUCCESS;
}
int check_duplicates(F_node *head, char *f_name)
{
    F_node *temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->f_name, f_name) == 0)
        {
            return SUCCESS;
        }
        temp = temp->link;
    }
    return FAILURE;
}
int print_filenames(F_node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return FAILURE;
    }
    F_node *temp = head;
    while (temp != NULL)
    {
        printf("%s \n", temp->f_name);
        temp = temp->link;
    }
    return SUCCESS;
}
int get_index(char *word)
{
    if (word == NULL || word[0] == '\0')
    {
        return 0;
    }

    int index;
    if (isalpha((unsigned char)word[0]))
    {
        // Convert the first character to uppercase and calculate its hash index.
        index = toupper((unsigned char)word[0]) - 'A' + 1;
        return index;
    }
    return 0;
}