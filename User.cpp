#include "User.h"
#include "Client.h"
#include "Freelancer.h"
#include "Admin.h"
#include "Platform.h"
#include <iostream>
#include <stdexcept>

// ============================================================================
// ROLE CONVERSION HELPERS
// ============================================================================
std::string userRoleToString(UserRole role) {
    switch (role) {
        case UserRole::Client:     return "Client";
        case UserRole::Freelancer: return "Freelancer";
        case UserRole::Admin:      return "Admin";
    }
    throw std::invalid_argument("Unknown UserRole value.");
}

UserRole stringToUserRole(const std::string& roleStr) {
    if (roleStr == "Client")     return UserRole::Client;
    if (roleStr == "Freelancer") return UserRole::Freelancer;
    if (roleStr == "Admin")      return UserRole::Admin;
    throw std::invalid_argument("Invalid UserRole string: " + roleStr);
}

// ============================================================================
// BASE USER IMPLEMENTATION
// ============================================================================
User::User(int id, const std::string& name, const std::string& email,
           const std::string& password)
    : id(id), name(name), email(email), password(password) {
    if (id <= 0) {
        throw std::invalid_argument("User ID must be positive.");
    }
    if (name.empty() || email.empty() || password.empty()) {
        throw std::invalid_argument("User name, email, and password cannot be empty.");
    }
}

bool User::verifyPassword(const std::string& attempt) const {
    return password == attempt;
}

std::string User::toFileRecord() const {
    return std::to_string(id) + "|" + getRole() + "|" + name + "|" + email + "|" + password;
}

void User::setName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("User name cannot be empty.");
    }
    name = newName;
}

void User::setEmail(const std::string& newEmail) {
    if (newEmail.empty()) {
        throw std::invalid_argument("User email cannot be empty.");
    }
    email = newEmail;
}

void User::setPassword(const std::string& newPass) {
    if (newPass.empty()) {
        throw std::invalid_argument("User password cannot be empty.");
    }
    password = newPass;
}

// ============================================================================
// CLIENT IMPLEMENTATION
// ============================================================================
Client::Client(int id, const std::string& name, const std::string& email, const std::string& password)
    : User(id, name, email, password) {}

void Client::displayInfo() const {
    std::cout << "\n[CLIENT PROFILE]\n";
    std::cout << "User ID : " << id << "\n";
    std::cout << "Name    : " << name << "\n";
    std::cout << "Email   : " << email << "\n";
    std::cout << "Role    : " << getRole() << "\n";
}

void Client::displayMenu(Platform& platform) {
    bool active = true;
    while (active) {
        std::cout << "\n======================================================\n";
        std::cout << "           CLIENT DASHBOARD - " << name << "\n";
        std::cout << "======================================================\n";
        std::cout << "1. Post a New Job\n";
        std::cout << "2. View My Posted Jobs\n";
        std::cout << "3. View Applicants for a Job\n";
        std::cout << "4. Hire a Freelancer\n";
        std::cout << "5. Mark Job as Completed\n";
        std::cout << "6. View Profile Details\n";
        std::cout << "7. Review a Completed Job\n";
        std::cout << "8. Logout\n";
        std::cout << "------------------------------------------------------\n";

        int choice = Platform::getValidatedInt("Enter choice (1-8): ", 1, 8);
        switch (choice) {
            case 1:
                platform.postJob(id);
                break;
            case 2:
                platform.viewClientJobs(id);
                break;
            case 3:
                platform.viewApplicantsForJob(id);
                break;
            case 4:
                platform.hireFreelancer(id);
                break;
            case 5:
                platform.markJobComplete(id);
                break;
            case 6:
                displayInfo();
                break;
            case 7:
                platform.reviewCompletedJob(id);
                break;
            case 8:
                std::cout << "\nLogging out from Client Dashboard...\n";
                platform.logoutUser();
                active = false;
                break;
            default:
                break;
        }
    }
}

// ============================================================================
// FREELANCER IMPLEMENTATION
// ============================================================================
Freelancer::Freelancer(int id, const std::string& name, const std::string& email, const std::string& password)
    : User(id, name, email, password) {}

void Freelancer::displayInfo() const {
    std::cout << "\n[FREELANCER PROFILE - VERIFIED STUDENT]\n";
    std::cout << "User ID : " << id << "\n";
    std::cout << "Name    : " << name << "\n";
    std::cout << "Email   : " << email << " (Verified College Student)\n";
    std::cout << "Role    : " << getRole() << "\n";
}

void Freelancer::displayMenu(Platform& platform) {
    bool active = true;
    while (active) {
        std::cout << "\n======================================================\n";
        std::cout << "         FREELANCER DASHBOARD - " << name << "\n";
        std::cout << "======================================================\n";
        std::cout << "1. Browse All Open Jobs\n";
        std::cout << "2. Search Jobs by Keyword\n";
        std::cout << "3. Apply for a Job\n";
        std::cout << "4. View My Applications & Status\n";
        std::cout << "5. View Profile Details\n";
        std::cout << "6. My Reviews\n";
        std::cout << "7. Logout\n";
        std::cout << "------------------------------------------------------\n";

        int choice = Platform::getValidatedInt("Enter choice (1-7): ", 1, 7);
        switch (choice) {
            case 1:
                platform.browseOpenJobs();
                break;
            case 2:
                platform.searchJobsByKeyword();
                break;
            case 3:
                platform.applyForJob(id);
                break;
            case 4:
                platform.viewFreelancerApplications(id);
                break;
            case 5:
                displayInfo();
                break;
            case 6:
                platform.viewFreelancerReviews(id);
                break;
            case 7:
                std::cout << "\nLogging out from Freelancer Dashboard...\n";
                platform.logoutUser();
                active = false;
                break;
            default:
                break;
        }
    }
}

// ============================================================================
// ADMIN IMPLEMENTATION
// ============================================================================
Admin::Admin(int id, const std::string& name, const std::string& email, const std::string& password)
    : User(id, name, email, password) {}

void Admin::displayInfo() const {
    std::cout << "\n[ADMINISTRATOR PROFILE]\n";
    std::cout << "User ID : " << id << "\n";
    std::cout << "Name    : " << name << "\n";
    std::cout << "Email   : " << email << "\n";
    std::cout << "Role    : " << getRole() << "\n";
}

void Admin::displayMenu(Platform& platform) {
    bool active = true;
    while (active) {
        std::cout << "\n======================================================\n";
        std::cout << "          ADMINISTRATOR CONTROL CONSOLE               \n";
        std::cout << "======================================================\n";
        std::cout << "1. View All Registered Users\n";
        std::cout << "2. View All System Jobs\n";
        std::cout << "3. View All System Applications\n";
        std::cout << "4. Remove a User\n";
        std::cout << "5. View Profile Details\n";
        std::cout << "6. Logout\n";
        std::cout << "------------------------------------------------------\n";

        int choice = Platform::getValidatedInt("Enter choice (1-6): ", 1, 6);
        switch (choice) {
            case 1:
                platform.viewAllUsers();
                break;
            case 2:
                platform.viewAllJobs();
                break;
            case 3:
                platform.viewAllApplications();
                break;
            case 4:
                platform.removeUser(id);
                break;
            case 5:
                displayInfo();
                break;
            case 6:
                std::cout << "\nLogging out from Administrator Console...\n";
                platform.logoutUser();
                active = false;
                break;
            default:
                break;
        }
    }
}
