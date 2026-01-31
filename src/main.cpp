#include "AddressBook.h"
#include "ConsoleUI.h"

int main() {
    AddressBook book;
    ConsoleUI ui(book, "data.txt");
    ui.run();
    return 0;
}
