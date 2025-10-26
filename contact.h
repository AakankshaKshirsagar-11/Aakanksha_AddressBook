#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>

typedef struct Contact
{
    char name[50];
    char phone[20];
    char email[50];
}Contact;

typedef struct AddressBook
{
    struct Contact contacts[100];
    int contactCount;
}AddressBook;

void createContact(struct AddressBook *addressBook);
int searchContact(AddressBook *addressBook,int search);
void editContact(AddressBook *addressBook,int edit);
void deleteContact(AddressBook *addressBook,int delete);
void listContacts(struct AddressBook *addressBook);
void initialize(struct AddressBook *addressBook);
void saveContactsToFile(struct AddressBook *AddressBook);

#endif
