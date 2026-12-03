#ifndef CAMPUSGIG_CLIENT_H
#define CAMPUSGIG_CLIENT_H

#include "User.h"

/**
 * @class Client
 * @brief Represents clients who post jobs, view applicants, and hire freelancers.
 */
class Client : public User {
public:
    Client(int id, const std::string& name, const std::string& email, const std::string& password);
    void displayMenu(Platform& platform) override;
    void displayInfo() const override;
    UserRole getRoleType() const override { return UserRole::Client; }
};

#endif // CAMPUSGIG_CLIENT_H
