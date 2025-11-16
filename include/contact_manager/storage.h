#ifndef STORAGE_H
#define STORAGE_H

#include <vector>
#include <string>
#include "contact.h"

namespace contact_manager {

    class ContactStorage {
    public:
        explicit ContactStorage(std::string  filename);


        void addContact(const contact_user::Contact& contact);
        [[nodiscard]] std::vector<contact_user::Contact> getAllContacts() const;

        void removeContact(const contact_user::Contact &contact);
        contact_user::Contact* findContact(const std::string& name);


        void save() const;
        void load();

    private:
        std::string filename_;
        std::vector<contact_user::Contact> contacts_;
    };

}

#endif
