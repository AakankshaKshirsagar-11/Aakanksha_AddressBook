/*
Name: Aakanksha Narayan Kshirsagar
Date: 10/10/2025
Description: This file contains all the main functions to manage an address book:
             - Create new contacts with validation
             - Search contacts by name, phone, or email
             - Edit contact details
             - Delete contacts
             - List all contacts in a tabular format
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
//#include "populate.h"

//function to print all saved contacts
void listContacts(struct AddressBook *addressBook) 
{
    /* Defining the logic for print the contacts */
    printf("\nCONTCACT LIST- \n\n");
    printf("%-25s %-15s %-30s\n","NAME","PHONE","EMAIL");
    printf("-------------------------------------------------------------------------------\n");
    
    //running loop till all contacts and printing them
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-25s %-15s %-30s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

}

//function to initialize address book
void initialize(struct AddressBook *addressBook) {

    //start with zero contacts
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);

    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

//function to save contacts and exit 
void saveAndExit(struct AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//function to create a new contact
void createContact(struct AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    int flag;
    char Name[30];
    char number[20];
    char mail[50];

    //function declarations for validation
    int valid_name(char* );
    int valid_phone(char*, AddressBook*);
    int valid_mail(char*, AddressBook*);

    //for getting valid name
    do
    { 
        flag = valid_name(Name);

    }while(!flag);

    //for getting valid phone number
    do
    {
        flag = valid_phone(number, addressBook);
    }while(!flag);

    //for getting valid email
    do
    {
        flag = valid_mail(mail,addressBook);

    }while(!flag);

    //after validating all data(name, number, email) storein array of structures
    int index = addressBook->contactCount;
    strcpy(addressBook->contacts[index].name,Name);
    strcpy(addressBook->contacts[index].phone,number);
    strcpy(addressBook->contacts[index].email,mail);

    //increase contact count
    addressBook->contactCount++;

}

//function to check entered name is valid
int valid_name(char* name)
{
    //taking full name including spaces from user and reading it
    printf("\nEnter the name: ");
    scanf(" %[^\n]", name);   
    getchar();
    
    //declaring and initalizing extra variable
    int flag = 1;

    //checking if name starts with a space
    if (name[0] == ' ') 
    {
        printf("\nError : Name should not start with space\n");
        return 0;  
    }

    //Checking if name has only alphabets and spaces
    int i = 0;
    while (name[i] != '\0') 
    {
        char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' ')) 
        {
            printf("\nError : Name should contain only alphabets and spaces\n");
            flag = 0;
            break;
        }
        i++;
    }

    //return flag if name is valid
    return flag;
}

//Function to check phone number is valid
int valid_phone(char* phone, AddressBook* addressBook)
{
    //taking number from user and reading it
    printf("Enter the Phone Number: ");
    scanf("%s", phone);
    getchar();

    //declaring and initalizing extra variables
    int flag = 1;
    int count = 0;

    //Checking only digits are entered
    while(phone[count] != '\0')
    {
        if(phone[count] < '0' || phone[count] > '9')
        {
            flag = 0;
        }
        count++;
    }

    //Checking phone number has exactly 10 digits
    if(count != 10)
    {
        flag = 0;
        printf("Enter only 10 digits\n");
    }
    
    //Checking phone number already exists
    for(int i=0; i<addressBook->contactCount; i++)
    {
        int res = strcmp(addressBook->contacts[i].phone, phone);
        if(res==0)
        {
            printf("\nError : Enter unique Phone Number\n");
            flag = 0;
            return flag;
        }
    }

    //if number is valid return flag
    return flag;
}

//Function to checking email is valid
int valid_mail(char* mail, AddressBook* addressBook)
{
        int flag = 1;
        printf("Enter email address: ");
        scanf("%s",mail);
        getchar();

        //declaring and initalizing extra variables
        int i=0, countat = 0, countdot=0;

        //Finding the total number of characters in the entered email
        int length = strlen(mail);

        //Checking each character in email
        while(mail[i] != '\0')
        {
            if((mail[0] != '@' && mail[i] >= 'a' && mail[i] <= 'z' && mail[0] != '.') || (mail[i] == '.' || mail[i] == '@'))
            {
                i++;
                if(mail[i] == '@' )
                {
                    countat++;
                }
                if(mail[i] == '.')
                {
                    countdot++;
                }
            }
            else
            {
                flag = 0;
                if(mail[0] == '@')
                {
                    printf("\n@ Should not be used first\n");
                }
                else if(mail[0] == '.')
                {
                    printf("\n. Should not be used first\n");
                }
                else
                {
                    printf("\nLetters Sholud be lowercase\n");
                }
                break;
            }
        }

        //Checking '@' is used exactly once
        if(countat > 1 || countat < 1)
        {
            flag = 0;
            printf("\nError : @ Should be used once\n");
        }

        //Checking '.' is used exactly once
        if(countdot > 1)
        {
            flag = 0;
            printf("\nError : . Should be used once\n");
        }
        
        // Checking email ends with ".com"
        int len = strlen(mail);
        int com = strcmp(mail+(len-4),".com");
        if(com != 0)
        {
            flag =0;
            printf("\nError : '.com' should used at last\n");
        }
        char* dot = strchr(mail,'@');
        int loc = ((mail+(len-4)) - dot);
        if(loc == 1)
        {
            flag = 0;
            printf("\nError : Enter domain name\n");
        }

        //Checking for unique email
        for(int i=0; i<addressBook->contactCount; i++)
            {
                int res = strcmp(addressBook->contacts[i].email,mail);
                if(res==0)
                {
                    printf("\nError : Enter unique mail\n");
                    flag = 0;
                    return flag;
                }
            }

        return flag;
}

//Function to search contacts by name, phone, or email
int searchContact(AddressBook *addressBook, int search)
{
    //seperate functions to search contacts by name, phone, or email
    int byName(AddressBook*);
    int byPhone(AddressBook*);
    int byEmail(AddressBook*);
    int choice;

    int ret = 0;
    int flag = 0;
    do
    {
        //printing search menu
        printf("\nSearch Contacts:\n");
        printf("1. By Name\n");
        printf("2. By Number\n");
        printf("3. By Email\n");
        printf("4. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar();
        
        //function calls
        switch (choice)                     
        {
        case 1:
            ret = byName(addressBook);
            break;
        case 2:
            ret = byPhone(addressBook);
            break;
        case 3:
            ret = byEmail(addressBook);
            break;
        case 4:
            ret = 1;
            flag = 1;
            break;
        default:
            printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 4 && search || !(ret));

    if(flag)
    {
        ret = 0;
    }
    if(!search)
    {
        return ret;
    }
}

int byName(AddressBook* addressBook)
{
    char name[30];          
    
    //taking name from user with spaces and reading it
    printf("Enter name to search : ");
    scanf("%[^\n]",name);

    // flag = 1 means name not found, print = 1 means name exist
    int flag = 1, print = 0;                               

    //Loop to check any contact has the given name
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].name, name) == 0)    

        //atleast one match found
        print = 1;                                              

    }

    //If any match found print table 
    if(print)                                                   
    {
        printf("\nSEARCHED CONTCACT - \n\n");
        printf("%-5s %-25s %-15s %-30s\n","ID.","NAME","PHONE","EMAIL");
        printf("-------------------------------------------------------------------------------\n");
    }

    //Loop to print matched contacts
    for(int i = 0; i < addressBook->contactCount; i++)                 
    {
        if(strcmp(addressBook->contacts[i].name, name) == 0)         
        {
            flag = 0;
            printf("%-5d %-25s %-15s %-30s\n",
                i,
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);

                return i;
        }
    }

    //if match not found print below message
    if(flag)                                                       
    {
        printf("\nNO MATCH FOUND ENTER RIGHT NAME...!\n");
        return 0;
    }
    
}

//Function to search contact by phone number
int byPhone(AddressBook* addressBook)
{
    char number[30];    
    
    // flag = 1 means name not found, print = 1 means name exist
    int flag = 1,print=0;  

    //taking phone from user and reading it
    printf("Enter the phone number to search: ");                             
    scanf("%[^\n]",number);

    //Checking number exists in address book
    for(int i = 0;i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,number) == 0)  
        
        //atleast one match found
        print = 1;                                                   

    }

    //If matches found, print table
    if(print)                                                       
    {
        printf("\nSEARCHED CONTCACT - \n\n");
        printf("%-5s %-25s %-15s %-30s\n","ID.","NAME","PHONE","EMAIL");
        printf("-------------------------------------------------------------------------------\n");
    }

    //Loop to print matched contacts
    for(int i=0; i<addressBook->contactCount; i++)                   
    {
        if(strcmp(addressBook->contacts[i].phone,number) == 0)      
        {
            //match found
            flag = 0;
            printf("%-5d %-25s %-15s %-30s\n",
                i,
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);

                return i;
        }
    }

    //If match not found print below message
    if(flag)
    {
        printf("\nNO MATCH FOUND ENTER RIGHT NUMBER...!\n");     
        return 0;     
    }
}

//function to search contact by email
int byEmail(AddressBook* addressBook)
{
    char mail[30];       
    
    // flag = 1 means name not found, print = 1 means name exist
    int flag = 1,print = 0;   
    
    //taking email from user and reading it
    printf("Enter email to search :");
    scanf("%[^\n]",mail);

    //Checking email exists in address book
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail) == 0)  
        
        //atleast one match found
        print = 1;                                                    

    }

    //If matches found, print table
    if(print)                                                         
    {
        printf("\nSEARCHED CONTCACT - \n\n");
        printf("%-5s %-25s %-15s %-30s\n","ID.","NAME","PHONE","EMAIL");
        printf("-------------------------------------------------------------------------------\n");
    }

    //Loop to print matched contacts
    for(int i=0; i<addressBook->contactCount; i++)                    
    {
        if(strcmp(addressBook->contacts[i].email,mail) == 0)         
        {
            //match found
            flag = 0;
            printf("%-5d %-25s %-15s %-30s\n",
                i,
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);

                return i;
        }
    }

    //If match not found, print message
    if(flag)                                                                
    {
        printf("\nNO MATCH FOUND ENTER RIGHT EMAIL...!\n"); 
        return 0;          
    }
}

//function to edit contact
void editContact(struct AddressBook *addressBook, int edit)
{
    /* Define the logic for Editcontact */
    
    int ret = searchContact(addressBook, edit);

    if(ret)
    {
    int opt;
    printf("\n*****EDIT CONTACT*****\n");
    printf("1.Edit Name\n2.Edit Phone\n3.Edit Email\n4.Exit\n");

    printf("\nPlease select one option from the above menu: ");
    scanf("%d", &opt);
    getchar();

    //Declaring editing functions
    void Edit_name(AddressBook*, int);
    void Edit_phone(AddressBook*, int);
    void Edit_email(AddressBook*, int);

    //function calls
    switch(opt)
    {
        case 1:
                Edit_name(addressBook, ret);
                break;
        case 2:
                Edit_phone(addressBook, ret);
                break;
        case 3: 
                Edit_email(addressBook, ret);
                break;
        case 4: 
                break;
        default:
                printf("Enter valid option\n");
                break;
    }
    }
}

//function to edit name
void Edit_name(struct AddressBook *addressBook, int ret)
{
    char name[30];

    //flag variable for validation, Id variable to select contact
    int flag;
    int Id;

    //Loop until valid name is entered
    do
    {
        flag = valid_name(name);

    } while (!flag);

    strcpy(addressBook->contacts[ret].name, name);
    printf("Name Updated Sucessfully...!\n");
}

//function for edit phone
void Edit_phone(struct AddressBook *addressBook, int ret)
{
    char phone[30];

    //flag variable for validation, Id variable to select contact
    int flag;
    int Id;

    //Loop until valid phone number is entered
    do
    {
        flag = valid_phone(phone, addressBook);

    } while (!flag);

    strcpy(addressBook->contacts[ret].phone, phone);
    printf("Phone Number Updated Sucessfully...!\n");
}

//function for edit email
void Edit_email(struct AddressBook *addressBook, int ret)
{
    char email[30];

    //flag variable for validation, Id variable to select contact
    int flag;
    int Id;

    //Loop until valid email is entered
    do
    {
        flag = valid_mail(email, addressBook);

    } while (!flag);

    strcpy(addressBook->contacts[ret].email, email);
    printf("Email Updated Sucessfully...!\n");
}

//function for delete contact
void deleteContact(struct AddressBook *addressBook, int delete)
{
    /* Define the logic for deletecontact */
    int ret = searchContact(addressBook, delete);

    if(ret)
    {
    //Id of contact to delete
    int Id;
    printf("\nEnter the Id Number to delete: ");
    scanf("%d", &Id);

    //Check for valid Id
    if (Id >= addressBook->contactCount || Id < 0)
    {
        printf("Enter Valid Id!\n");
        return;
    }

    //Shift all contacts after deleted one
    for (int i = Id; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    //decrease total contact count
    addressBook->contactCount--;
    printf("Contact Deleted Successfully...!\n");
}
}