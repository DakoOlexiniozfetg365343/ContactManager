    #ifndef CONTACT_H
    #define CONTACT_H

    #include <string>
    #include <nlohmann/json.hpp>
    #include <utility>

    namespace contact_user {
        class Contact {
        public:
            Contact() = default;
            explicit Contact(std::string  name) : name_(std::move(name)) {}
            Contact(std::string name, std::string phone, std::string email);



            [[nodiscard]] const std::string& getName() const;
            [[nodiscard]] const std::string& getPhone() const;
            [[nodiscard]] const std::string& getEmail() const;


            void setName(const std::string& name);
            void setPhone(const std::string& phone);
            void setEmail(const std::string& email);


            [[nodiscard]] nlohmann::json toJson() const;
            static Contact fromJson(const nlohmann::json& j);

        private:
            std::string name_;
            std::string phone_;
            std::string email_;
        };
    }
    #endif