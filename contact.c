#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Listing contacts
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d\t %s\t %s\t %s\n", i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    // loadContactsFromFile(addressBook); // uncomment when file I/O ready
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}

void createContact(AddressBook *addressBook)
{
    char Name[50], Phone[50], Email[50];
    int n, p, e;

    // Take Name
    do
    {
        printf("Enter your name: ");
        scanf(" %[^\n]", Name);

        n = createname(Name);
        if (n == 0)
            printf("Error! : Invalid Name\n");
    } while (n == 0);

    // Take Phone
    do
    {
        printf("Enter Phone Number: ");
        scanf(" %[^\n]", Phone);

        p = createphone(Phone);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, Phone) == 0)
            {
                printf("Error! : Contact Already Exists\n");
                p = 0;
                break;
            }
        }
    } while (p == 0);

    // Take Email
    do
    {
        printf("Enter E-mail address: ");
        scanf(" %[^\n]", Email);

        e = createmail(Email);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, Email) == 0)
            {
                printf("Error! : Email Already Exists\n");
                e = 0;
                break;
            }
        }

        if (e == 0)
            printf("Error! : Invalid Email\n");

    } while (e == 0);

    strcpy(addressBook->contacts[addressBook->contactCount].name, Name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, Phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, Email);

    addressBook->contactCount++;
    printf("Contact Created Successfully!\n");
}

// Validate name
int createname(char *name)
{
    int i = 0;
    if (name[0] == ' ' || name[0] == '.')
        return 0;

    while (name[i])
    {
        if (!(isalpha(name[i]) || name[i] == ' '))
            return 0;

        if (name[i] == ' ' && name[i + 1] == ' ')
            return 0;
        i++;
    }
    return 1;
}

// Validate phone
int createphone(char *phone)
{
    int len = strlen(phone);

    for (int i = 0; i < len; i++)
    {
        if (!isdigit(phone[i]))
        {
            printf("Error! : All characters must be numbers\n");
            return 0;
        }
    }

    if (phone[0] == '0' || phone[0] == '1')
    {
        printf("Error! : Invalid starting digit\n");
        return 0;
    }

    if (len != 10)
    {
        printf("Error! : Phone number must be 10 digits\n");
        return 0;
    }

    return 1;
}

// Validate email
int createmail(char *email)
{
    int len = strlen(email);
    int count = 0;

    if (email[0] == '@' || email[0] == '.' ||
        email[len - 1] == '@' || email[len - 1] == '.')
        return 0;

    char *p = strchr(email, '@');
    if (p == NULL)
        return 0;

    if (!(strstr(p, ".com") || strstr(p, ".in") || strstr(p, ".edu")))
        return 0;

    for (int i = 0; i < len; i++)
    {
        if (!(isalnum(email[i]) || email[i] == '@' || email[i] == '.'))
            return 0;

        if (email[i] == '@')
            count++;

        if (count > 1)
            return 0;

        if ((email[i] == '@' && email[i + 1] == '@') ||
            (email[i] == '.' && email[i + 1] == '.'))
            return 0;
    }

    return 1;
}

// Search contact
int searchContact(AddressBook *addressBook)
{
    int search;
    char name[50], phone[20], email[50];

    do
    {
        printf("\nSearch By:\n1. Name\n2. Phone number\n3. Email\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &search);
        getchar(); // consume newline

        switch (search)
        {
        case 1:
            printf("Enter Name: ");
            scanf(" %[^\n]", name);
            searchbyname(addressBook, name);
            break;

        case 2:
            printf("Enter Phone Number: ");
            scanf(" %[^\n]", phone);
            searchbyphonenumber(addressBook, phone);
            break;

        case 3:
            printf("Enter Email: ");
            scanf(" %[^\n]", email);
            searchbyemail(addressBook, email);
            break;

        case 4:
            printf("Exiting search...\n");
            return 0;

        default:
            printf("Invalid choice\n");
        }
    } while (search != 4);

    return 0;
}

// Search by name
int searchbyname(AddressBook *addressBook, char *name)
{
    int found = 0;
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, name) == 0)
        {
            printf("%s\t%s\t%s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
        }
    }
    if (!found)
        printf("Contact name not found!\n");
    return found;
}

// Search by phone
int searchbyphonenumber(AddressBook *addressBook, char *phone)
{
    int found = 0;
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("Found: %s\t%s\t%s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
        }
    }
    if (!found)
        printf("Phone number not found!\n");
    return found;
}

// Search by email
int searchbyemail(AddressBook *addressBook, char *email)
{
    int found = 0;
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("Found: %s\t%s\t%s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
        }
    }
    if (!found)
        printf("Email not found!\n");
    return found;
}
void editContact(AddressBook *addressBook)
{
    int choice, found = 0;
    char name[50], phone[50], email[50];
    int index = -1;

    printf("\nEdit contact by:\n");
    printf("1. Name\n2. Phone\n3. Email\n4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); // consume newline

    int count = addressBook->contactCount;

    switch (choice)
    {
    case 1:
        printf("Enter the name to edit: ");
        scanf(" %[^\n]", name);
        for (int i = 0; i < count; i++)
        {
            if (strcmp(addressBook->contacts[i].name, name) == 0)
            {
                index = i;
                found = 1;
                break;
            }
        }
        break;

    case 2:
        printf("Enter the phone number to edit: ");
        scanf(" %[^\n]", phone);
        for (int i = 0; i < count; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                index = i;
                found = 1;
                break;
            }
        }
        break;

    case 3:
        printf("Enter the email to edit: ");
        scanf(" %[^\n]", email);
        for (int i = 0; i < count; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                index = i;
                found = 1;
                break;
            }
        }
        break;

    case 4:
        printf("Exit\n");
        return;

    default:
        printf("Invalid choice!\n");
        return;
    }

    if (!found)
    {
        printf("Contact not found!\n");
        return;
    }

    // Show contact found
    printf("\nContact found:\n");
    printf("Name : %s\nPhone: %s\nEmail: %s\n",
           addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);

    // Ask which field to edit
    int editchoice;
    printf("\nWhich one do you want to edit?\n");
    printf("1. Name\n2. Phone number\n3. Email\n4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &editchoice);
    getchar();

    char newname[50], newphone[50], newemail[50];
    int valid;

    switch (editchoice)
    {
    case 1:
        do
        {
            printf("Enter new name: ");
            scanf(" %[^\n]", newname);
            valid = createname(newname);
            if (!valid)
                printf("Invalid name\n");
        } while (!valid);
        strcpy(addressBook->contacts[index].name, newname);
        break;

    case 2:
        do
        {
            printf("Enter new phone number: ");
            scanf(" %[^\n]", newphone);
            valid = createphone(newphone);
            if (!valid)
                printf("Invalid phone number!\n");
        } while (!valid);
        strcpy(addressBook->contacts[index].phone, newphone);
        break;

    case 3:
        do
        {
            printf("Enter new email: ");
            scanf(" %[^\n]", newemail);
            valid = createmail(newemail);
            if (!valid)
                printf("Invalid email!\n");
        } while (!valid);
        strcpy(addressBook->contacts[index].email, newemail);
        break;

    case 4:
        printf("Exit\n");
        return;

    default:
        printf("Invalid option!\n");
        return;
    }

    printf("\nContact updated successfully!\n");
    return;
}
void deleteContact(AddressBook *addressBook)
{
    int choice, found = 0;
    char name[50], phone[50], email[50];
    int index = -1;

    printf("\nDelete contact by:\n");
    printf("1. Name\n2. Phone\n3. Email\n4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); // consume newline

    int count = addressBook->contactCount;

    switch (choice)
    {
    case 1:
        printf("Enter the name to delete: ");
        scanf(" %[^\n]", name);
        for (int i = 0; i < count; i++)
        {
            if (strcmp(addressBook->contacts[i].name, name) == 0)
            {
                index = i;
                found = 1;
                break;
            }
        }
        break;

    case 2:
        printf("Enter the phone number to delete: ");
        scanf(" %[^\n]", phone);
        for (int i = 0; i < count; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            {
                index = i;
                found = 1;
                break;
            }
        }
        break;

    case 3:
        printf("Enter the email to delete: ");
        scanf(" %[^\n]", email);
        for (int i = 0; i < count; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0)
            {
                index = i;
                found = 1;
                break;
            }
        }
        break;

    case 4:
        printf("Exiting delete menu.\n");
        return;

    default:
        printf("Invalid choice!\n");
        return;
    }

    if (!found)
    {
        printf("Contact not found!\n");
        return;
    }

    // Confirm before deletion
    printf("\nContact found:\n");
    printf("Name : %s\nPhone: %s\nEmail: %s\n",
           addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);

    char confirm;
    printf("\nAre you sure you want to delete this contact? (y/n): ");
    scanf(" %c", &confirm);

    if (tolower(confirm) != 'y')
    {
        printf("Deletion cancelled.\n");
        return;
    }

    // Shift all contacts after the deleted one
    for (int i = index; i < count - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}
