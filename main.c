/*  Name: S.srinuvasulu
    Batch: 26018F_349
    Project Name: Address Book
    Description: Developed a C-based Address Book application to create, search, edit, delete, and sort contact details using file handling.
                Implemented important validations such as 10-digit unique phone numbers, valid email format, duplicate checking, and name validation.
                Used structures, strings, functions, and file operations to efficiently store, retrieve, and manage contacts.*/



#include <stdio.h>
#include "contact.h"

// Entry point: initializes the address book and drives the main menu loop until the user exits.
int main() {
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    int choice;
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("\nNo more input available. Exiting.\n");
            return 0;
        }

        switch (choice) {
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
            case 5: {
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("4. Exit (cancel)\n");
                int sortChoice;
                printf("Enter your choice: ");
                if (scanf("%d", &sortChoice) != 1) {
                    printf("\nNo more input available. Exiting.\n");
                    return 0;
                }
                if (sortChoice != 4) {
                    listContacts(&addressBook, sortChoice);
                }
                break;
            }
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
