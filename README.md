# Address Book

A menu-driven contact management application written in C. Contacts are stored
in a file, so data persists between runs. The code is split into small modules
and built with a standard `Makefile`.

## Features

- Create a new contact
- Search contacts
- Edit an existing contact
- Delete a contact
- List all contacts
- Sort contacts by name, phone or email
- Persistent file-based storage
- Warning-clean C11 build (`-Wall -Wextra -Wpedantic`)

## Build

```bash
cd AddressBook-NewDesign
make
```

## Run

```bash
cd AddressBook-NewDesign
./addressbook
```

## Project layout

| File | Purpose |
|------|---------|
| `main.c` | menu loop and user interaction |
| `contact.c` | create / search / edit / delete / list / sort |
| `file.c` | save and load contacts from disk |
| `input.c` | safe user input helpers |
| `populate.c` | sample-data generation |
| `*.h` | module interfaces |

## Author

Abhiman New
