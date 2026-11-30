# Address Book (C)

A small console address book that stores its records in `contact.csv`.

## Build

```sh
make              # or:
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o addressbook main.c contact.c file.c input.c populate.c
```

In VS Code, run the **Build AddressBook** task (`.vscode/tasks.json`).
`gcc` must be on `PATH`.

## Run

```sh
./addressbook
```

## Features

- Create, search, edit and delete contacts by name, phone number or email.
- List all contacts sorted by name, phone or email.
- Validation: names are letters/spaces, phones are exactly 10 digits, emails
  must use one of `gmail.com`, `hotmail.com`, `yahoo.com`, `outlook.com`
  or `zoho.com`.
- Phone numbers and email addresses are unique; duplicate names are allowed
  and the program asks which contact you mean.
- Changes are saved automatically when the program exits (including on
  end-of-input), and loaded again on start.

## Data file

`contact.csv`, one record per line:

```
Name,Phone,Email
```

Malformed or oversized rows are reported on stderr and skipped; a missing
file simply means an empty address book. The program is limited to
`MAX_CONTACTS` (100) records.
