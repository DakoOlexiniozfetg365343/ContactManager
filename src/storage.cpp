#include <iostream>
#include <string>
#include <utility>
#include <fstream>
#include "../include/contact_manager/contact.h"
#include "../include/contact_manager/storage.h"


namespace contact_manager {

    ContactStorage::ContactStorage(std::string  filename)
        : filename_(std::move(filename)) { }

    void ContactStorage::addContact(const contact_user::Contact& contact){
        contacts_.push_back(contact);
    }

    void ContactStorage::removeContact(const contact_user::Contact& contact){
        contacts_.erase(std::remove_if(contacts_.begin(), contacts_.end(),
            [&](const contact_user::Contact& c){ return c.getName() == contact.getName(); }),
            contacts_.end());
    }
    std::vector<contact_user::Contact> ContactStorage::getAllContacts() const {
        return contacts_;
    }

    contact_user::Contact* ContactStorage::findContact(const std::string& name){
        for(contact_user::Contact& contact : contacts_){
            if(contact.getName() == name){
                return &contact;
            }
        }
        return nullptr;
    }
    void ContactStorage::save() const {
        nlohmann::json j_array = nlohmann::json::array();

        for(const contact_user::Contact& contact : contacts_) {
            j_array.push_back(contact.toJson());
        }

        std::ofstream outfile(filename_);
        if(!outfile) {
            std::cerr << "Cannot open file for writing: " << filename_ << std::endl;
            return;
        }

        outfile << j_array.dump(4);
    }

    void ContactStorage::load() {
        std::ifstream infile(filename_);
        if(!infile) {
            std::cerr << "Cannot open file for reading: " << filename_ << std::endl;
            return;
        }

        nlohmann::json j_array;
        infile >> j_array;

        contacts_.clear();

        for(const auto& j_item : j_array) {
            contacts_.push_back(contact_user::Contact::fromJson(j_item));
        }
    }




}
