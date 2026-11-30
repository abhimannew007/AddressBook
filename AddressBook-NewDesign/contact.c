#include "contact.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "file.h"
#include "input.h"

#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif

#define LOAD_STEPS    20
#define LOAD_DELAY_MS 10

typedef enum
{
    FIELD_NAME,
    FIELD_PHONE,
    FIELD_EMAIL
} Field;

/* ------------------------------------------------------------------ */
/* Helpers                                                            */
/* ------------------------------------------------------------------ */

static void sleep_ms(unsigned int milliseconds)
{
#if defined(_WIN32)
    Sleep(milliseconds);
#else
    usleep(milliseconds * 1000u);
#endif
}

/* Short cosmetic progress bar shown after a change is stored. */
static void show_loading(void)
{
    for (int step = 0; step <= LOAD_STEPS; step++)
    {
        printf("\rLoading... %3d%%", step * 100 / LOAD_STEPS);
        fflush(stdout);
        sleep_ms(LOAD_DELAY_MS);
    }
    printf("\n");
}

/* Portable, case-insensitive string comparison (replaces strcasecmp). */
static int compare_ignore_case(const char *left, const char *right)
{
    for (;;)
    {
        int a = tolower((unsigned char)*left);
        int b = tolower((unsigned char)*right);

        if (a != b)
            return a - b;
        if (a == '\0')
            return 0;

        left++;
        right++;
    }
}

static int equals_ignore_case(const char *left, const char *right)
{
    return compare_ignore_case(left, right) == 0;
}

static const char *field_label(Field field)
{
    switch (field)
    {
        case FIELD_NAME:  return "Name";
        case FIELD_PHONE: return "Phone Number";
        case FIELD_EMAIL: return "Email ID";
    }
    return "Value";
}

/* ------------------------------------------------------------------ */
/* Validation                                                         */
/* ------------------------------------------------------------------ */

static bool valid_name(const char *name)
{
    bool has_letter = false;

    for (const char *p = name; *p != '\0'; p++)
    {
        if (*p == ' ')
            continue;

        if (!isalpha((unsigned char)*p))
            return false;

        has_letter = true;
    }

    return has_letter;
}

static bool valid_phone(const char *phone)
{
    if (strlen(phone) != 10)
        return false;

    for (const char *p = phone; *p != '\0'; p++)
    {
        if (!isdigit((unsigned char)*p))
            return false;
    }

    return true;
}

static bool valid_email(const char *email)
{
    static const char *const allowedDomains[] = {
        "gmail.com", "hotmail.com", "yahoo.com", "outlook.com", "zoho.com"
    };

    const char *at = strchr(email, '@');

    /* Exactly one '@', with a non-empty local part. */
    if (at == NULL || at == email || strchr(at + 1, '@') != NULL)
        return false;

    /* Local part: letters, digits and . _ % + - only. */
    for (const char *p = email; p < at; p++)
    {
        unsigned char c = (unsigned char)*p;

        if (!isalnum(c) && strchr("._%+-", c) == NULL)
            return false;
    }

    /* The local part must start and end with a letter or digit and may not
       contain consecutive dots. */
    if (!isalnum((unsigned char)email[0]) || !isalnum((unsigned char)at[-1]))
        return false;

    for (const char *p = email; p + 1 < at; p++)
    {
        if (p[0] == '.' && p[1] == '.')
            return false;
    }

    for (size_t i = 0; i < sizeof allowedDomains / sizeof allowedDomains[0]; i++)
    {
        if (equals_ignore_case(at + 1, allowedDomains[i]))
            return true;
    }

    return false;
}

bool contact_is_valid(const Contact *contact)
{
    return valid_name(contact->name) &&
           valid_phone(contact->phone) &&
           valid_email(contact->email);
}

/* ------------------------------------------------------------------ */
/* Lookup helpers                                                     */
/* ------------------------------------------------------------------ */

/* ignoreIndex lets an edit keep the current value of the record being edited. */
static bool phone_exists(const AddressBook *addressBook, const char *phone, int ignoreIndex)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i != ignoreIndex && strcmp(addressBook->contacts[i].phone, phone) == 0)
            return true;
    }
    return false;
}

static bool email_exists(const AddressBook *addressBook, const char *email, int ignoreIndex)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i != ignoreIndex && equals_ignore_case(addressBook->contacts[i].email, email))
            return true;
    }
    return false;
}

static bool contact_matches(const Contact *contact, Field field, const char *value)
{
    switch (field)
    {
        case FIELD_NAME:  return equals_ignore_case(contact->name, value);
        case FIELD_PHONE: return strcmp(contact->phone, value) == 0;
        case FIELD_EMAIL: return equals_ignore_case(contact->email, value);
    }
    return false;
}

/* Collects the indexes of every matching contact; returns the count. */
static int find_matches(const AddressBook *addressBook, Field field,
                        const char *value, int indexes[], int capacity)
{
    int count = 0;

    for (int i = 0; i < addressBook->contactCount && count < capacity; i++)
    {
        if (contact_matches(&addressBook->contacts[i], field, value))
            indexes[count++] = i;
    }

    return count;
}

/* ------------------------------------------------------------------ */
/* Prompts                                                            */
/* ------------------------------------------------------------------ */

/* Asks for a field value and validates it against that field's rules. */
static bool read_field(Field field, const char *prompt, char *out, size_t capacity)
{
    char line[INPUT_MAX];

    for (;;)
    {
        if (!readText(prompt, line, sizeof line))
            return false;

        bool valid = false;
        switch (field)
        {
            case FIELD_NAME:  valid = valid_name(line);  break;
            case FIELD_PHONE: valid = valid_phone(line); break;
            case FIELD_EMAIL: valid = valid_email(line); break;
        }

        if (!valid)
        {
            printf("Invalid %s, please re-enter it.\n", field_label(field));
            continue;
        }

        if (strlen(line) >= capacity)
        {
            printf("%s is too long (maximum %zu characters).\n",
                   field_label(field), capacity - 1);
            continue;
        }

        memcpy(out, line, strlen(line) + 1);
        return true;
    }
}

static bool choose_field(Field *field)
{
    int option;

    for (;;)
    {
        printf("\n1. By Name\n");
        printf("2. By Phone Number\n");
        printf("3. By Email ID\n");

        if (!readInt("Choose an option: ", &option))
            return false;

        switch (option)
        {
            case 1: *field = FIELD_NAME;  return true;
            case 2: *field = FIELD_PHONE; return true;
            case 3: *field = FIELD_EMAIL; return true;
            default: printf("Error: no such option.\n"); break;
        }
    }
}

/* Asks which contact the user means. Returns an index, or -1 to cancel. */
static int select_contact(AddressBook *addressBook)
{
    Field field;
    char value[EMAIL_LEN];

    if (!choose_field(&field))
        return -1;

    if (!read_field(field, "Enter the search value: ", value, sizeof value))
        return -1;

    int indexes[MAX_CONTACTS];
    int count = find_matches(addressBook, field, value, indexes, MAX_CONTACTS);

    if (count == 0)
    {
        printf("Contact not found.\n");
        return -1;
    }

    if (count == 1)
        return indexes[0];

    /* Duplicate names (or a hand-edited file) can match more than once. */
    printf("Multiple contacts match:\n");
    for (int i = 0; i < count; i++)
    {
        printf("%d.\n", i + 1);
        printf("  Name  : %s\n", addressBook->contacts[indexes[i]].name);
        printf("  Phone : %s\n", addressBook->contacts[indexes[i]].phone);
        printf("  Email : %s\n", addressBook->contacts[indexes[i]].email);
    }

    for (;;)
    {
        int pick;

        if (!readInt("Enter the number of the contact (0 to cancel): ", &pick))
            return -1;
        if (pick == 0)
            return -1;
        if (pick >= 1 && pick <= count)
            return indexes[pick - 1];

        printf("Invalid number, please try again.\n");
    }
}

/* ------------------------------------------------------------------ */
/* Public API                                                         */
/* ------------------------------------------------------------------ */

void initialize(AddressBook *addressBook)
{
    memset(addressBook, 0, sizeof *addressBook);

    int loaded = loadContactsFromFile(addressBook);

    if (loaded < 0)
        printf("No saved contacts found. Starting with an empty address book.\n");
    else
        printf("Loaded %d contact(s) from %s.\n", loaded, DATA_FILE);

    /* Optional: start with demo data when the book is empty.
       if (addressBook->contactCount == 0)
           populateAddressBook(addressBook); */
}

int saveAndExit(AddressBook *addressBook)
{
    if (saveContactsToFile(addressBook) != 0)
    {
        printf("Error: could not save contacts to %s.\n", DATA_FILE);
        return -1;
    }

    printf("Saved %d contact(s) to %s.\n", addressBook->contactCount, DATA_FILE);
    return 0;
}

void createContact(AddressBook *addressBook)
{
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];

    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("The address book is full (%d contacts).\n", MAX_CONTACTS);
        printf("Delete a contact before adding a new one.\n");
        return;
    }

    if (!read_field(FIELD_NAME, "Enter the Name: ", name, sizeof name))
        return;

    for (;;)
    {
        if (!read_field(FIELD_PHONE, "Enter the Phone Number: ", phone, sizeof phone))
            return;

        if (phone_exists(addressBook, phone, -1))
        {
            printf("Phone Number already exists, please re-enter the Phone Number.\n");
            continue;
        }
        break;
    }

    for (;;)
    {
        if (!read_field(FIELD_EMAIL, "Enter the Email ID: ", email, sizeof email))
            return;

        if (email_exists(addressBook, email, -1))
        {
            printf("Email ID already exists, please re-enter the Email ID.\n");
            continue;
        }
        break;
    }

    Contact *contact = &addressBook->contacts[addressBook->contactCount++];
    strcpy(contact->name, name);
    strcpy(contact->phone, phone);
    strcpy(contact->email, email);

    show_loading();
    printf("Contact created successfully.\n");
}

void searchContact(AddressBook *addressBook)
{
    Field field;
    char value[EMAIL_LEN];

    if (addressBook->contactCount == 0)
    {
        printf("The address book is empty.\n");
        return;
    }

    if (!choose_field(&field))
        return;

    if (!read_field(field, "Enter the search value: ", value, sizeof value))
        return;

    int indexes[MAX_CONTACTS];
    int count = find_matches(addressBook, field, value, indexes, MAX_CONTACTS);

    if (count == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("%d contact(s) found:\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("%d.\n", i + 1);
        printf("  Name  : %s\n", addressBook->contacts[indexes[i]].name);
        printf("  Phone : %s\n", addressBook->contacts[indexes[i]].phone);
        printf("  Email : %s\n", addressBook->contacts[indexes[i]].email);
    }
}

void editContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("The address book is empty.\n");
        return;
    }

    int index = select_contact(addressBook);
    if (index < 0)
        return;

    Contact *contact = &addressBook->contacts[index];

    printf("Editing:\n");
    printf("  Name  : %s\n", contact->name);
    printf("  Phone : %s\n", contact->phone);
    printf("  Email : %s\n", contact->email);

    int option;
    printf("\n1. Edit Name\n");
    printf("2. Edit Phone Number\n");
    printf("3. Edit Email ID\n");
    printf("0. Cancel\n");

    if (!readInt("Choose the field to edit: ", &option))
        return;

    if (option == 0)
    {
        printf("Edit cancelled.\n");
        return;
    }

    if (option < 1 || option > 3)
    {
        printf("Error: no such option.\n");
        return;
    }

    Field field = (option == 1) ? FIELD_NAME
                : (option == 2) ? FIELD_PHONE
                                : FIELD_EMAIL;

    char prompt[64];
    snprintf(prompt, sizeof prompt, "Enter the new %s: ", field_label(field));

    if (field == FIELD_NAME)
    {
        if (!read_field(FIELD_NAME, prompt, contact->name, sizeof contact->name))
            return;
    }
    else if (field == FIELD_PHONE)
    {
        char phone[PHONE_LEN];

        for (;;)
        {
            if (!read_field(FIELD_PHONE, prompt, phone, sizeof phone))
                return;

            if (phone_exists(addressBook, phone, index))
            {
                printf("That Phone Number belongs to another contact, please re-enter it.\n");
                continue;
            }
            break;
        }

        strcpy(contact->phone, phone);
    }
    else
    {
        char email[EMAIL_LEN];

        for (;;)
        {
            if (!read_field(FIELD_EMAIL, prompt, email, sizeof email))
                return;

            if (email_exists(addressBook, email, index))
            {
                printf("That Email ID belongs to another contact, please re-enter it.\n");
                continue;
            }
            break;
        }

        strcpy(contact->email, email);
    }

    show_loading();
    printf("Contact updated successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("The address book is empty.\n");
        return;
    }

    int index = select_contact(addressBook);
    if (index < 0)
        return;

    Contact *contact = &addressBook->contacts[index];

    printf("Deleting:\n");
    printf("  Name  : %s\n", contact->name);
    printf("  Phone : %s\n", contact->phone);
    printf("  Email : %s\n", contact->email);

    int confirm;
    if (!readInt("Delete this contact? (1 = yes, 0 = no): ", &confirm))
        return;

    if (confirm != 1)
    {
        printf("Delete cancelled.\n");
        return;
    }

    /* Shift the remaining records down; i + 1 is always a valid index. */
    for (int i = index; i < addressBook->contactCount - 1; i++)
        addressBook->contacts[i] = addressBook->contacts[i + 1];

    addressBook->contactCount--;
    memset(&addressBook->contacts[addressBook->contactCount], 0, sizeof(Contact));

    show_loading();
    printf("Contact deleted successfully.\n");
}

/* ------------------------------------------------------------------ */
/* Listing                                                            */
/* ------------------------------------------------------------------ */

static int compare_contacts(const Contact *left, const Contact *right, Field field)
{
    int result;

    switch (field)
    {
        case FIELD_NAME:  result = compare_ignore_case(left->name, right->name);   break;
        case FIELD_PHONE: result = strcmp(left->phone, right->phone);              break;
        case FIELD_EMAIL: result = compare_ignore_case(left->email, right->email); break;
        default:          result = 0;                                              break;
    }

    /* Deterministic tie-break so equal keys keep a stable, readable order. */
    if (result == 0 && field != FIELD_NAME)
        result = compare_ignore_case(left->name, right->name);

    return result;
}

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    Field field;

    switch (sortCriteria)
    {
        case 1: field = FIELD_NAME;  break;
        case 2: field = FIELD_PHONE; break;
        case 3: field = FIELD_EMAIL; break;
        default:
            printf("Error: no such option.\n");
            return;
    }

    if (addressBook->contactCount == 0)
    {
        printf("The address book is empty.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - 1 - i; j++)
        {
            if (compare_contacts(&addressBook->contacts[j],
                                 &addressBook->contacts[j + 1], field) > 0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    printf("\n%d contact(s):\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d.\n", i + 1);
        printf("  Name  : %s\n", addressBook->contacts[i].name);
        printf("  Phone : %s\n", addressBook->contacts[i].phone);
        printf("  Email : %s\n", addressBook->contacts[i].email);
    }
}
