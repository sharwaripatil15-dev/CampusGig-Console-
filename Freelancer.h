#ifndef CAMPUSGIG_FREELANCER_H
#define CAMPUSGIG_FREELANCER_H

#include "User.h"

/**
 * @class Freelancer
 * @brief Represents authenticated college student freelancers who browse and apply for jobs.
 */
class Freelancer : public User {
public:
    Freelancer(int id, const std::string& name, const std::string& email, const std::string& password);
    void displayMenu(Platform& platform) override;
    void displayInfo() const override;
    UserRole getRoleType() const override { return UserRole::Freelancer; }
};

#endif // CAMPUSGIG_FREELANCER_H
