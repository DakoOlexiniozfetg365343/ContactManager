#include <iostream>
#include <string>
#include "../include/contact_manager/contact.h"
#include "../include/contact_manager/storage.h"

void printMenu() {
    std::cout << "1.Add new contact(name,phone,email) \n";
    std::cout << "2.Show all contacts \n";
    std::cout << "3.Search for contact by name \n";
    std::cout << "4.Delete contact \n";
    std::cout << "5.Exit\n";
}



int main() {
    contact_manager::ContactStorage storage("contacts.json");
    while (true) {
        printMenu();
        std::cout << "Hi,enter your number to choose:  \n";
        int number = 0;
        std::cin >> number;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (number) {
            case 1: {
                std::cout << "Enter your name: \n";
                std::string tempName;
                getline(std::cin, tempName);

                std::cout << "Enter your phone: \n";
                std::string tempPhone;
                getline(std::cin, tempPhone);
                if (tempPhone.empty()) {
                    std::cout << "Phone not correct!\n";
                    break;
                }

                std::cout << "Enter your email: \n";
                std::string tempEmail;
                getline(std::cin, tempEmail);
                if (tempEmail.find('@') == std::string::npos) {
                    std::cout << "Email not correct!\n";
                    break;
                }

                contact_user::Contact tempContact(tempName, tempPhone, tempEmail);

                storage.addContact(tempContact);
                storage.save();
                break;
            }
            case 2: {
                std::vector<contact_user::Contact> tempContacts = storage.getAllContacts();
                int i = 1;
                for (const auto& contact : tempContacts) {
                    std::cout << i << ": ";
                    std::cout << "Contact name: " << contact.getName() << "\n";
                    std::cout << "Contact phone: " << contact.getPhone() << "\n";
                    std::cout << "Email: " << contact.getEmail() << "\n";
                    i++;
                }
                break;
            }
            case 3: {
                std::vector<contact_user::Contact> contactsForFind = storage.getAllContacts();

                std::cout << "Enter contact's name:  \n";
                std::string Name;
                getline(std::cin, Name);

                bool wasFound = false;

                for (const auto& contact : contactsForFind) {
                    if (contact.getName() == Name) {
                        std::cout << "Contact was successfully found \n";
                        std::cout << "Contact phone: " << contact.getPhone() << "\n";
                        std::cout << "Email: " << contact.getEmail() << "\n";
                        wasFound = true;
                    }
                }
                if (!wasFound) {
                    std::cout << "Contact was not found \n";
                }
                break;
            }

            case 4: {
                std::cout << "Enter contact's name: \n";
                std::string name;
                std::getline(std::cin, name);

                const contact_user::Contact* found = storage.findContact(name);
                if (found) {
                    storage.removeContact(*found);
                    std::cout << "Contact removed successfully.\n";
                } else {
                    std::cout << "Contact not found!\n";
                }

                break;
            }

            case 5: {
                storage.save();
                return 0;
            }

            default: {
                std::cout << "Invalid choice \n";
                break;
            };
        }

    }
}