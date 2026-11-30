#include <stdio.h>
#include <stdlib.h>

#include "contact.h"
#include "file.h"
#include "input.h"

static AddressBook addressBook;
static int contactsSaved;

static void saveOnExit(void)
{
    if (contactsSaved)
        return;

    if (saveContactsToFile(&addressBook) != 0)
        fprintf(stderr, "Error: could not save contacts to %s.\n", DATA_FILE);
}

static void printMenu(void)
{
    printf("\nAddress Book Menu:\n");
    printf("1. Create contact\n");
    printf("2. Search contact\n");
    printf("3. Edit contact\n");
    printf("4. Delete contact\n");
    printf("5. List all contacts\n");
    printf("6. Exit\n");
}

int main(void)
{
    int choice;

    initialize(&addressBook);

    /* Guarantees that contacts typed before EOF/Ctrl+Z are not lost. */
    atexit(saveOnExit);

    for (;;)
    {
        printMenu();

        if (!readInt("Enter your choice: ", &choice))
            break; /* end of input: leave through saveOnExit() */

        switch (choice)
        {
            case 1:
                createContact(&addressBook);
                break;

            case 2:
                searchContact(&addressBook);
                break;

            case 3:
                editContact(&addressBook);
                break;

            case 4:
                deleteContact(&addressBook);
                break;

            case 5:
            {
                int sortChoice;

                printf("\nSelect sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");

                if (!readInt("Enter your choice: ", &sortChoice))
                    break;

                listContacts(&addressBook, sortChoice);
                break;
            }

            case 6:
                printf("Saving and Exiting...\n");
                contactsSaved = (saveAndExit(&addressBook) == 0);
                return contactsSaved ? 0 : 1;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    printf("\n");
    return 0;
}
