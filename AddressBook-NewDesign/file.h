#ifndef FILE_H
#define FILE_H

#include "contact.h"

#define DATA_FILE "contact.csv"

/* Returns 0 on success, -1 on failure (the error is printed to stderr). */
int saveContactsToFile(AddressBook *addressBook);

/* Returns the number of contacts loaded (0 or more), or -1 when the file
   cannot be opened. Malformed rows are reported and skipped. */
int loadContactsFromFile(AddressBook *addressBook);

#endif /* FILE_H */
