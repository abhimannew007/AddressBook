#ifndef APP_H
#define APP_H

/* Runs one complete address-book session (menu loop) and returns the
   process exit code. main() and the test harness both use this entry
   point, so the tested code is exactly the code that ships. */
int run_address_book(void);

#endif /* APP_H */
