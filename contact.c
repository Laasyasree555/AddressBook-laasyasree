#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

static int matches[100];
static int matchCount = 0;

void listContacts(AddressBook *addressBook) 
{
    printf("%-5s %-10s %-12s %-20s\n", "S.No", "Name", "Phone", "Email");
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d ", i+1);
        printf("%-10s ", addressBook->contacts[i].name);
        printf("%-12s ", addressBook->contacts[i].phone);
        printf("%-20s\n", addressBook->contacts[i].email);
    }
    
}

void initialize(AddressBook *addressBook) {  
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
 //   saveContactsToFile(addressBook); Save contacts to file
    
}


int phonenumber(AddressBook *addressBook, char *temp)
{
    int i;
    if((temp[0] <= '5') || strlen(temp) != 10)
    {
        printf("Enter 10-digits number only and the first digit must be greater than 5\n");
        return 0;
    }
    for(i = 0; i < strlen(temp); i++)
    {
        if(!(temp[i] >= '0' && temp[i] <= '9'))
        {
            printf("Enter numbers between 0-9 only\n");
            return 0;
        }
    }
    for(i= 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, temp) == 0)
        {
            return 2;
        }
    }
    return 1;
}

int emailid(AddressBook *addressBook, char *temp)
{
    int i, index;
    for(i = 0; i < strlen(temp); i++)
    {
        if(temp[i] == '@')
        {
            index = i;
            break;
        }
    }
    if(index < 1)
    {
        printf("Enter valid email atleast one character should be there before @\nEnter again: \n");
        return 0;
    }  
    if(strstr(temp, ".com") == NULL)
    {
        printf("Enter valid email Id\n");
        return 0;
    }
    for(i= 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, temp) == 0)
        {
            return 2;
        }
    }
    return 1;
}
void createContact(AddressBook *addressBook)
{
    char temp[20];
    int flag = 0;
    printf("Enter name: ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);

    while(flag != 1)
    {
        printf("Enter mobile number: ");
        scanf(" %s", temp);
        int res = phonenumber(addressBook, temp);
        if(res == 1)
        {
        strcpy(addressBook->contacts[addressBook->contactCount].phone, temp);
        flag++;
        }
        else if(res == 2)
        printf("Contact already exists\n");
    }

    flag = 0;
    while (flag != 1)
    {
        printf("Enter email Id: ");
        scanf(" %s", temp);
        int out = emailid(addressBook, temp);
        if(out == 1)
        {
        strcpy(addressBook->contacts[addressBook->contactCount].email, temp);
        flag++;
    }
    else if(out == 2)
    printf("Email already exists\n");
	/* Define the logic to create a Contacts */
}
(addressBook->contactCount)++;
}

void searchContact(AddressBook *addressBook) 
{
    int choice, found = 0;
    char search[20];
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    switch(choice)
    {
        case 1: printf("Enter name to search: ");
        scanf(" %[^\n]", search);
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strstr(addressBook->contacts[i].name, search) != NULL)
            {
                found++;
                matches[found-1] = i;
                matchCount = found;
                printf("%-6d %-20.20s %-12s %-30s\n", found, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }
        }
        if(found == 0)
        {
            printf("Contact does not exist!\n");
        }
        break;

        case 2:
        {
        int i;
        printf("Enter mobile number to search: ");
        scanf(" %s", search);
        int res = phonenumber(addressBook, search);
        if(res == 2)
        {
            for(i = 0; i< addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, search) == 0)
                {
                    found++;
                    matches[found-1] = i;
                    matchCount = found;
                    printf("%-6d %-20.20s %-12s %-30s\n", found, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    break; 
                }
            }
        }
        if(found == 0)
        printf("No contact found\n");
        break;
    }
        
        case 3:
        printf("Enter Email Id to search: ");
        scanf(" %s", search);
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].email, search) == 0)
            {
                found++;
                matches[found-1] = i;
                matchCount = found;
                printf("%-6d %-20.20s %-12s %-30s\n", found, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                break;
            }
        }
        if(found == 0)
        printf("No contact found\n");
        break;
    }
}
void editContact(AddressBook *addressBook)
{
	//Define the logic for Editcontact 
    int sno, index, choice;
    char input[20], temp[50];
    if(addressBook->contactCount == 0)
    {
        printf("Address Book is Empty\n");
        return;
    }
    searchContact(addressBook);
    if(matchCount == 0)
    return;
    printf("Enter S.No of the contact to edit: ");
    scanf(" %s", input);
    sno = atoi(input);
    if(sno < 1 || sno > matchCount)
    {
        printf("Invalid S.No\n");
        return;
    }
    index = matches[sno-1];
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
        switch(choice)
    {
        case 1:
        printf("Enter new name: ");
        scanf(" %[^\n]", temp);
        strcpy(addressBook->contacts[index].name, temp);
        printf("Contact updated successfully!\n");
        break;

        case 2:
        printf("Enter new phone number: ");
        scanf(" %49s", temp);
        {
            int res = phonenumber(addressBook, temp);
            if(res == 1)
            {
                strcpy(addressBook->contacts[index].phone, temp);
                printf("Contact updated successfully!\n");
            }
            else if(res == 2)
                printf("Phone number already exists\n");
        }
        break;

        case 3:
        printf("Enter new email: ");
        scanf(" %49s", temp);
        {
            int res = emailid(addressBook, temp);
            if(res == 1)
            {
                strcpy(addressBook->contacts[index].email, temp);
                printf("Contact updated successfully!\n");
            }
            else if(res == 2)
                printf("Email already exists\n");
        }
        break;

        default:
        printf("Invalid choice\n");
        break;
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
   int sno, index;
   char input[20];
   if(addressBook->contactCount == 0)
   {
    printf("Address Book is Empty\n");
    return;
   }
   searchContact(addressBook);
   if(matchCount == 0)
   return;
   printf("Enter S.No of the contact to delete: ");
   scanf(" %s", input);
   sno = atoi(input);

    if(sno < 1 || sno > matchCount)
    {
        printf("Invalid S.No\n");
        return;
    }
    index = matches[sno-1];
    for(int i = index; i < addressBook->contactCount-1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i+1];
    }
    addressBook->contactCount--;
    printf("Contact deleted Successfully!\n");
}