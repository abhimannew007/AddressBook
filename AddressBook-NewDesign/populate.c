#include "populate.h"

/* Dummy contact data (optional, see initialize() in contact.c). */
static const Contact dummyContacts[] = {
    {"John Doe",     "1234567890", "john.doe@gmail.com"},
    {"Alice Smith",  "0987654321", "alice.smith@outlook.com"},
    {"Bob Johnson",  "1112223333", "bob.johnson@hotmail.com"},
    {"Carol White",  "4445556666", "carol.white@yahoo.com"},
    {"David Brown",  "7778889999", "david.brown@zoho.com"},
    {"Eve Davis",    "6665554444", "eve.davis@gmail.com"},
    {"Frank Miller", "3334445555", "frank.miller@outlook.com"},
    {"Grace Wilson", "2223334444", "grace.wilson@hotmail.com"},
    {"Hannah Clark", "5556667777", "hannah.clark@yahoo.com"},
    {"Ian Lewis",    "8889990000", "ian.lewis@zoho.com"}
};

void populateAddressBook(AddressBook *addressBook)
{
    int count = (int)(sizeof dummyContacts / sizeof dummyContacts[0]);

    for (int i = 0; i < count && addressBook->contactCount < MAX_CONTACTS; i++)
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
}
