#include "file.h"

#include <stdio.h>
#include <string.h>

/* Longest well-formed row ("name,phone,email" + newline) plus slack. */
#define LINE_LEN (NAME_LEN + PHONE_LEN + EMAIL_LEN + 8)

static void strip_line_ending(char *text)
{
    size_t len = strlen(text);
    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r'))
        text[--len] = '\0';
}

int saveContactsToFile(AddressBook *addressBook)
{
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL)
    {
        perror(DATA_FILE);
        return -1;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        const Contact *contact = &addressBook->contacts[i];

        if (fprintf(file, "%s,%s,%s\n",
                    contact->name, contact->phone, contact->email) < 0)
        {
            perror(DATA_FILE);
            fclose(file);
            return -1;
        }
    }

    if (fclose(file) != 0)
    {
        perror(DATA_FILE);
        return -1;
    }

    return 0;
}

int loadContactsFromFile(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL)
        return -1; /* first run: no data file yet, not an error */

    char line[LINE_LEN + 2];
    int lineNumber = 0;
    int extraRows = 0;

    while (fgets(line, sizeof line, file) != NULL)
    {
        lineNumber++;

        /* fgets() without a newline and without EOF means the line was too
           long for the buffer: discard the rest of it and skip the row. */
        if (strchr(line, '\n') == NULL && !feof(file))
        {
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF)
            {
            }

            fprintf(stderr, "Warning: line %d of %s is too long; skipped.\n",
                    lineNumber, DATA_FILE);
            continue;
        }

        strip_line_ending(line);

        if (line[0] == '\0')
            continue;

        if (addressBook->contactCount >= MAX_CONTACTS)
        {
            extraRows++;
            continue;
        }

        char *secondField = strchr(line, ',');
        char *thirdField = (secondField != NULL) ? strchr(secondField + 1, ',') : NULL;

        if (secondField == NULL || thirdField == NULL)
        {
            fprintf(stderr, "Warning: malformed line %d of %s; skipped.\n",
                    lineNumber, DATA_FILE);
            continue;
        }

        *secondField = '\0';
        *thirdField = '\0';

        const char *name = line;
        const char *phone = secondField + 1;
        const char *email = thirdField + 1;

        if (name[0] == '\0' || phone[0] == '\0' || email[0] == '\0' ||
            strlen(name) >= NAME_LEN ||
            strlen(phone) >= PHONE_LEN ||
            strlen(email) >= EMAIL_LEN)
        {
            fprintf(stderr, "Warning: line %d of %s has a missing or oversized field; skipped.\n",
                    lineNumber, DATA_FILE);
            continue;
        }

        Contact contact;
        strcpy(contact.name, name);
        strcpy(contact.phone, phone);
        strcpy(contact.email, email);

        if (!contact_is_valid(&contact))
        {
            fprintf(stderr, "Warning: line %d of %s is not a valid contact; skipped.\n",
                    lineNumber, DATA_FILE);
            continue;
        }

        addressBook->contacts[addressBook->contactCount++] = contact;
    }

    if (extraRows > 0)
        fprintf(stderr, "Warning: %d extra row(s) were ignored (limit is %d contacts).\n",
                extraRows, MAX_CONTACTS);

    fclose(file);
    return addressBook->contactCount;
}
