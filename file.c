/*
Name: Aakanksha Narayan Kshirsagar
Date: 10/10/2025
Description: This file handles saving contacts to a file and
             - loading contacts from a file in the address book.
*/

#include <stdio.h>
#include "file.h"

//function to save all contacts into csv file
void saveContactsToFile(struct AddressBook *addressBook)
{
    //open file in write mode
    FILE* fp = fopen("addressBook.csv", "w");

    //writing total number of contacts on the first line
    fprintf(fp, "%d\n", addressBook->contactCount);

    //writing each contacts details
    for(int i=0; i<addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", 
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }

    //close the file after writing
    fclose(fp);
}

//Function to load all contacts from the CSV file
void loadContactsFromFile(struct AddressBook *addressBook) 
{
    //Open file in read mode
    FILE* fp = fopen("addressBook.csv", "r");

    //Reading the total number of contacts from the first line
    fscanf(fp, "%d\n", &addressBook->contactCount);

    //Read each contact’s details from the file
    for(int i=0; i<addressBook->contactCount; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n", 
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }

    //Close the file after reading
    fclose(fp);
}
