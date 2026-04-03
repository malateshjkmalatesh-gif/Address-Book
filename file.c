#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "w");
    if (!fp)
    {
        printf("Error: Unable to save contacts to file.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.txt", "r");
    if (!fp)
    {
        printf("No previous contact file found. Starting fresh.\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), fp))
    {
        Contact c;
        if (sscanf(line, "%49[^,],%19[^,],%49[^\n]", c.name, c.phone, c.email) == 3)
        {
            addressBook->contacts[addressBook->contactCount++] = c;
        }
    }

    fclose(fp);
    printf("Contacts loaded successfully!\n");
}