#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// Sorts the address book by name/phone/email (bubble sort) and prints every contact.
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    if (addressBook->contactCount == 0) {
        printf("No contacts to display.\n");
        return;
    }

    // Sort contacts based on the chosen criteria (simple bubble sort)
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = 0; j < addressBook->contactCount - 1 - i; j++) {
            int shouldSwap = 0;

            if (sortCriteria == 1 && strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0) {
                shouldSwap = 1;
            } else if (sortCriteria == 2 && strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0) {
                shouldSwap = 1;
            } else if (sortCriteria == 3 && strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0) {
                shouldSwap = 1;
            }

            if (shouldSwap) {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    printf("\n%-25s %-15s %-30s\n", "Name", "Phone", "Email");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("%-25s %-15s %-30s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

// Resets the address book, loads any saved contacts, and only adds the dummy contacts if none were loaded.
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);

    // Only add the dummy contacts if there's nothing saved yet
    if (addressBook->contactCount == 0) {
        populateAddressBook(addressBook);
    }
}

// Saves all contacts to file and exits the program.
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// Prompts for a new contact's name, phone and email (each with up to 3 validation attempts) and adds it.
void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }

    char name[50];
    char phone[20];
    char email[50];
    int attempts;
    int valid;
    int len;

    // ---- Name: at least 3 characters, letters and spaces only, no double spaces ----
    attempts = 0;
    valid = 0;
    while (attempts < 3 && !valid) {
        printf("Enter the name: ");
        if (scanf(" %49[^\n]", name) != 1) {
            printf("\nNo more input available. Exiting.\n");
            exit(EXIT_SUCCESS);
        }

        valid = 1;
        len = strlen(name);

        if (len < 3) {
            printf("Error Message: Name must contain at least 3 characters\n");
            valid = 0;
        }

        if (valid) {
            for (int i = 0; i < len; i++) {
                char c = name[i];
                if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
                    printf("Error Message: Name should contain only alphabets\n");
                    valid = 0;
                    break;
                }
            }
        }

        if (valid) {
            for (int i = 0; i < len - 1; i++) {
                if (name[i] == ' ' && name[i + 1] == ' ') {
                    printf("Error Message: Name should not contain double spaces\n");
                    valid = 0;
                    break;
                }
            }
        }

        if (!valid) {
            attempts++;
        }
    }
    if (!valid) {
        printf("Maximum attempts reached for name. Contact not added.\n");
        return;
    }

    // ---- Phone: exactly 10 digits, first digit 6-9, digits only, unique ----
    attempts = 0;
    valid = 0;
    while (attempts < 3 && !valid) {
        printf("Enter the phone number: ");
        if (scanf(" %19[^\n]", phone) != 1) {
            printf("\nNo more input available. Exiting.\n");
            exit(EXIT_SUCCESS);
        }

        valid = 1;
        len = strlen(phone);

        for (int i = 0; i < len; i++) {
            if (phone[i] < '0' || phone[i] > '9') {
                printf("Error Message: Other than Digits any other Character not allowed in phone number\n");
                valid = 0;
                break;
            }
        }

        if (valid && len != 10) {
            printf("Error Message: Phone number must contain exactly 10 digits\n");
            valid = 0;
        }

        if (valid && (phone[0] < '6' || phone[0] > '9')) {
            printf("Error Message: First digit must be between 6 and 9\n");
            valid = 0;
        }

        if (valid) {
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
                    printf("Error Message: This phone number already exists in contacts\n");
                    valid = 0;
                    break;
                }
            }
        }

        if (!valid) {
            attempts++;
        }
    }
    if (!valid) {
        printf("Maximum attempts reached for phone number. Contact not added.\n");
        return;
    }

    // ---- Email: lowercase+digits only, exactly one @, exactly one ., dot after
    //      @, at least one char between @ and ., ends exactly with .com, unique ----
    attempts = 0;
    valid = 0;
    while (attempts < 3 && !valid) {
        printf("Enter the email: ");
        if (scanf(" %49[^\n]", email) != 1) {
            printf("\nNo more input available. Exiting.\n");
            exit(EXIT_SUCCESS);
        }

        valid = 1;
        len = strlen(email);
        int atCount = 0, dotCount = 0;
        int atPos = -1, dotPos = -1;

        for (int i = 0; i < len; i++) {
            char c = email[i];
            if (c == '@') {
                atCount++;
                atPos = i;
            } else if (c == '.') {
                dotCount++;
                dotPos = i;
            } else if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
                printf("Error Message: Invalid symbol (only lowercase letters and digits are allowed)\n");
                valid = 0;
                break;
            }
        }

        if (valid && atCount == 0) {
            printf("Error Message: Missing @\n");
            valid = 0;
        }
        if (valid && atCount > 1) {
            printf("Error Message: Multiple @ symbols are not allowed\n");
            valid = 0;
        }
        if (valid && dotCount != 1) {
            printf("Error Message: Email must contain exactly one . (dot)\n");
            valid = 0;
        }
        if (valid && dotPos < atPos) {
            printf("Error Message: The . (dot) must appear after the @ symbol\n");
            valid = 0;
        }
        if (valid && (dotPos - atPos <= 1)) {
            printf("Error Message: There must be at least one character between @ and .\n");
            valid = 0;
        }
        if (valid && strcmp(email + dotPos + 1, "com") != 0) {
            printf("Error Message: Extra characters after the domain\n");
            valid = 0;
        }

        if (valid) {
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, email) == 0) {
                    printf("Error Message: This email already exists in contacts\n");
                    valid = 0;
                    break;
                }
            }
        }

        if (!valid) {
            attempts++;
        }
    }
    if (!valid) {
        printf("Maximum attempts reached for email. Contact not added.\n");
        return;
    }

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    addressBook->contactCount++;

    printf("Contact added successfully!\n");
}

// Lets the user search by name, phone, or email (or exit); shows a picker if several contacts share a name.
void searchContact(AddressBook *addressBook) 
{
    int choice;
    printf("\nSearch by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        printf("\nNo more input available. Exiting.\n");
        exit(EXIT_SUCCESS);
    }

    char input[50];
    int matches[MAX_CONTACTS];
    int matchCount = 0;

    switch (choice) {
        case 1:
            printf("Enter the name: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].name, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 2:
            printf("Enter the phone number: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 3:
            printf("Enter the email: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 4:
            return;
        default:
            printf("Error Message: Invalid choice\n");
            return;
    }

    if (matchCount == 0) {
        printf("No contact found matching that search.\n");
        return;
    }

    int index = matches[0];

    if (matchCount > 1) {
        printf("\nMultiple contacts found:\n");
        for (int i = 0; i < matchCount; i++) {
            printf("%d. Name: %s, Phone: %s, Email: %s\n", i + 1,
                   addressBook->contacts[matches[i]].name,
                   addressBook->contacts[matches[i]].phone,
                   addressBook->contacts[matches[i]].email);
        }

        int pick;
        printf("Select the record number to view: ");
        if (scanf("%d", &pick) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }

        if (pick < 1 || pick > matchCount) {
            printf("Error Message: Invalid selection\n");
            return;
        }
        index = matches[pick - 1];
    }

    printf("\nContact found:\n");
    printf("Name: %s\n", addressBook->contacts[index].name);
    printf("Phone: %s\n", addressBook->contacts[index].phone);
    printf("Email: %s\n", addressBook->contacts[index].email);
}

// Lets the user find a contact by name, phone, or email (or exit), then repeatedly edit
// name/phone/email fields (re-validated with the same rules as createContact) until they exit.
void editContact(AddressBook *addressBook)
{
    int choice;
    printf("\nFind the contact to edit by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        printf("\nNo more input available. Exiting.\n");
        exit(EXIT_SUCCESS);
    }

    char input[50];
    int matches[MAX_CONTACTS];
    int matchCount = 0;

    switch (choice) {
        case 1:
            printf("Enter the name: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].name, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 2:
            printf("Enter the phone number: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 3:
            printf("Enter the email: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 4:
            return;
        default:
            printf("Error Message: Invalid choice\n");
            return;
    }

    if (matchCount == 0) {
        printf("No contact found matching that search.\n");
        return;
    }

    int index = matches[0];

    if (matchCount > 1) {
        printf("\nMultiple contacts found:\n");
        for (int i = 0; i < matchCount; i++) {
            printf("%d. Name: %s, Phone: %s, Email: %s\n", i + 1,
                   addressBook->contacts[matches[i]].name,
                   addressBook->contacts[matches[i]].phone,
                   addressBook->contacts[matches[i]].email);
        }

        int pick;
        printf("Select the record number to edit: ");
        if (scanf("%d", &pick) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }

        if (pick < 1 || pick > matchCount) {
            printf("Error Message: Invalid selection\n");
            return;
        }
        index = matches[pick - 1];
    }

    printf("\nCurrent contact details:\n");
    printf("Name: %s\n", addressBook->contacts[index].name);
    printf("Phone: %s\n", addressBook->contacts[index].phone);
    printf("Email: %s\n", addressBook->contacts[index].email);

    int done = 0;
    while (!done) {
        int field;
        printf("\nWhat would you like to edit?\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &field) != 1) {
            printf("\nNo more input available. Exiting.\n");
            exit(EXIT_SUCCESS);
        }

        int attempts;
        int valid;
        int len;

        switch (field) {
            case 1: {
                char newName[50];
                attempts = 0;
                valid = 0;
                while (attempts < 3 && !valid) {
                    printf("Enter the new name: ");
                    if (scanf(" %49[^\n]", newName) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }

                    valid = 1;
                    len = strlen(newName);

                    if (len < 3) {
                        printf("Error Message: Name must contain at least 3 characters\n");
                        valid = 0;
                    }
                    if (valid) {
                        for (int i = 0; i < len; i++) {
                            char c = newName[i];
                            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
                                printf("Error Message: Name should contain only alphabets\n");
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (valid) {
                        for (int i = 0; i < len - 1; i++) {
                            if (newName[i] == ' ' && newName[i + 1] == ' ') {
                                printf("Error Message: Name should not contain double spaces\n");
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (!valid) {
                        attempts++;
                    }
                }
                if (!valid) {
                    printf("Maximum attempts reached. Name not changed.\n");
                    break;
                }
                strcpy(addressBook->contacts[index].name, newName);
                printf("Name updated successfully!\n");
                break;
            }
            case 2: {
                char newPhone[20];
                attempts = 0;
                valid = 0;
                while (attempts < 3 && !valid) {
                    printf("Enter the new phone number: ");
                    if (scanf(" %19[^\n]", newPhone) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }

                    valid = 1;
                    len = strlen(newPhone);

                    for (int i = 0; i < len; i++) {
                        if (newPhone[i] < '0' || newPhone[i] > '9') {
                            printf("Error Message: Other than Digits any other Character not allowed in phone number\n");
                            valid = 0;
                            break;
                        }
                    }
                    if (valid && len != 10) {
                        printf("Error Message: Phone number must contain exactly 10 digits\n");
                        valid = 0;
                    }
                    if (valid && (newPhone[0] < '6' || newPhone[0] > '9')) {
                        printf("Error Message: First digit must be between 6 and 9\n");
                        valid = 0;
                    }
                    if (valid) {
                        for (int i = 0; i < addressBook->contactCount; i++) {
                            if (i != index && strcmp(addressBook->contacts[i].phone, newPhone) == 0) {
                                printf("Error Message: This phone number already exists in contacts\n");
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (!valid) {
                        attempts++;
                    }
                }
                if (!valid) {
                    printf("Maximum attempts reached. Phone number not changed.\n");
                    break;
                }
                strcpy(addressBook->contacts[index].phone, newPhone);
                printf("Phone number updated successfully!\n");
                break;
            }
            case 3: {
                char newEmail[50];
                attempts = 0;
                valid = 0;
                while (attempts < 3 && !valid) {
                    printf("Enter the new email: ");
                    if (scanf(" %49[^\n]", newEmail) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }

                    valid = 1;
                    len = strlen(newEmail);
                    int atCount = 0, dotCount = 0;
                    int atPos = -1, dotPos = -1;

                    for (int i = 0; i < len; i++) {
                        char c = newEmail[i];
                        if (c == '@') {
                            atCount++;
                            atPos = i;
                        } else if (c == '.') {
                            dotCount++;
                            dotPos = i;
                        } else if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
                            printf("Error Message: Invalid symbol (only lowercase letters and digits are allowed)\n");
                            valid = 0;
                            break;
                        }
                    }

                    if (valid && atCount == 0) {
                        printf("Error Message: Missing @\n");
                        valid = 0;
                    }
                    if (valid && atCount > 1) {
                        printf("Error Message: Multiple @ symbols are not allowed\n");
                        valid = 0;
                    }
                    if (valid && dotCount != 1) {
                        printf("Error Message: Email must contain exactly one . (dot)\n");
                        valid = 0;
                    }
                    if (valid && dotPos < atPos) {
                        printf("Error Message: The . (dot) must appear after the @ symbol\n");
                        valid = 0;
                    }
                    if (valid && (dotPos - atPos <= 1)) {
                        printf("Error Message: There must be at least one character between @ and .\n");
                        valid = 0;
                    }
                    if (valid && strcmp(newEmail + dotPos + 1, "com") != 0) {
                        printf("Error Message: Extra characters after the domain\n");
                        valid = 0;
                    }
                    if (valid) {
                        for (int i = 0; i < addressBook->contactCount; i++) {
                            if (i != index && strcmp(addressBook->contacts[i].email, newEmail) == 0) {
                                printf("Error Message: This email already exists in contacts\n");
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (!valid) {
                        attempts++;
                    }
                }
                if (!valid) {
                    printf("Maximum attempts reached. Email not changed.\n");
                    break;
                }
                strcpy(addressBook->contacts[index].email, newEmail);
                printf("Email updated successfully!\n");
                break;
            }
            case 4:
                done = 1;
                break;
            default:
                printf("Error Message: Invalid choice\n");
                break;
        }
    }
}

// Lets the user find a contact by name, phone, or email (or exit), confirms with them, then deletes it.
void deleteContact(AddressBook *addressBook)
{
    int choice;
    printf("\nFind the contact to delete by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        printf("\nNo more input available. Exiting.\n");
        exit(EXIT_SUCCESS);
    }

    char input[50];
    int matches[MAX_CONTACTS];
    int matchCount = 0;

    switch (choice) {
        case 1:
            printf("Enter the name: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].name, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 2:
            printf("Enter the phone number: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 3:
            printf("Enter the email: ");
            if (scanf(" %49[^\n]", input) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 4:
            return;
        default:
            printf("Error Message: Invalid choice\n");
            return;
    }

    if (matchCount == 0) {
        printf("No contact found matching that search.\n");
        return;
    }

    int index = matches[0];

    if (matchCount > 1) {
        printf("\nMultiple contacts found with that name:\n");
        for (int i = 0; i < matchCount; i++) {
            printf("%d. Name: %s, Phone: %s, Email: %s\n", i + 1,
                   addressBook->contacts[matches[i]].name,
                   addressBook->contacts[matches[i]].phone,
                   addressBook->contacts[matches[i]].email);
        }

        int pick;
        printf("Select the record number to delete: ");
        if (scanf("%d", &pick) != 1) { printf("\nNo more input available. Exiting.\n"); exit(EXIT_SUCCESS); }

        if (pick < 1 || pick > matchCount) {
            printf("Error Message: Invalid selection\n");
            return;
        }
        index = matches[pick - 1];
    }

    printf("\nYou are about to delete this contact:\n");
    printf("Name: %s\n", addressBook->contacts[index].name);
    printf("Phone: %s\n", addressBook->contacts[index].phone);
    printf("Email: %s\n", addressBook->contacts[index].email);

    char confirm;
    printf("Are you sure you want to delete this contact? (y/n): ");
    if (scanf(" %c", &confirm) != 1) {
        printf("\nNo more input available. Exiting.\n");
        exit(EXIT_SUCCESS);
    }

    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}
