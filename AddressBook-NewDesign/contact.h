#ifndef CONTACT_H
#define CONTACT_H

#include <stdbool.h>

#define MAX_CONTACTS 100
#define NAME_LEN     50
#define PHONE_LEN    20
#define EMAIL_LEN    50

typedef struct
{
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
} Contact;

typedef struct
{
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

/* Menu actions */
void initialize(AddressBook *addressBook);
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
int  saveAndExit(AddressBook *addressBook);

/* True when a contact satisfies all field rules. Used by the file loader
   so that a hand-edited CSV can never introduce invalid records. */
bool contact_is_valid(const Contact *contact);

#endif /* CONTACT_H */
