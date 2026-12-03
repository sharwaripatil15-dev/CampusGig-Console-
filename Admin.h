#ifndef CAMPUSGIG_ADMIN_H
#define CAMPUSGIG_ADMIN_H

#include "User.h"

/**
 * @class Admin
 * @brief Represents system administrators who manage users, inspect marketplace jobs, and moderate.
 */
class Admin : public User {
public:
    Admin(int id, const std::string& name, const std::string& email, const std::string& password);
    void displayMenu(Platform& platform) override;
    void displayInfo() const override;
    UserRole getRoleType() const override { return UserRole::Admin; }
};

#endif // CAMPUSGIG_ADMIN_H
