/*
Name: Aakanksha Narayan Kshirsagar
Date: 10/10/2025
Description: Provides a menu to create, search, edit, delete, list, and save contacts.
*/

#include<stdio.h>
#include "contact.h"

int main() 
{
    int choice;

	int edit = 0, delete = 0, search = 1;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do 
    {
	printf("\nAddress Book Menu:\n");
	printf("1. Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Save contacts\n");
	printf("7. Exit\n");
	printf("\nEnter your choice: ");
	scanf("%d", &choice);

	switch (choice) 
	{
	    case 1:
		createContact(&addressBook);
		break;
	    case 2:
		searchContact(&addressBook, search);
		break;
	    case 3:
		editContact(&addressBook, edit);
		break;
	    case 4:
		deleteContact(&addressBook, delete);
		break;
	    case 5:
		listContacts(&addressBook);
		break;
	    case 6:
		printf("Saving...\n");
		saveContactsToFile(&addressBook);
		break;
		case 7:
		printf("Exiting...\n");
		break;
	    default:
		printf("Invalid choice. Please try again.\n");
	}
    } while (choice != 7);

    return 0;
}
