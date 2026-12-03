#ifndef CAMPUSGIG_USER_H
#define CAMPUSGIG_USER_H

#include <string>

// Forward declaration of Platform to break circular dependencies
class Platform;

/**
 * @enum UserRole
 * @brief Strongly-typed roles for system actors.
 */
enum class UserRole {
    Client,
    Freelancer,
    Admin
};

std::string userRoleToString(UserRole role);
UserRole stringToUserRole(const std::string& roleStr);

/**
 * @class User
 * @brief Abstract base class defining the common identity and interface for all system actors.
 *
 * Demonstrates Abstraction, Inheritance, Encapsulation, and Runtime Polymorphism.
 * Enforces pure virtual displayMenu(), displayInfo(), and getRoleType() methods.
 */
class User {
protected:
    int id;
    std::string name;
    std::string email;
    std::string password;

public:
    User(int id, const std::string& name, const std::string& email,
         const std::string& password);
    virtual ~User() = default;

    // Pure virtual methods enforcing runtime polymorphism
    virtual void displayMenu(Platform& platform) = 0;
    virtual void displayInfo() const = 0;
    virtual UserRole getRoleType() const = 0;

    // Authentication & Persistence
    bool verifyPassword(const std::string& attempt) const;
    std::string toFileRecord() const;

    // Getters (Encapsulation)
    int getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getEmail() const { return email; }
    std::string getRole() const { return userRoleToString(getRoleType()); }

    // Setters with invariant validation
    void setName(const std::string& newName);
    void setEmail(const std::string& newEmail);
    void setPassword(const std::string& newPass);
};

#endif // CAMPUSGIG_USER_H
