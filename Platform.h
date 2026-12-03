#ifndef CAMPUSGIG_PLATFORM_H
#define CAMPUSGIG_PLATFORM_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include "User.h"
#include "Job.h"
#include "Application.h"
#include "Review.h"

/**
 * @class Platform
 * @brief Central controller managing users, jobs, applications, reviews, and system lifecycle.
 */
class Platform {
    friend class Review;

private:
    std::vector<std::unique_ptr<User>> users;
    std::vector<Job> jobs;
    std::vector<Application> applications;
    std::vector<Review> reviews;
    User* currentUser; // Non-owning observer pointer into users
    int nextUserId;
    int nextJobId;
    int nextReviewId;

    // File persistence paths
    const std::string usersFile = "users.txt";
    const std::string jobsFile = "jobs.txt";
    const std::string applicationsFile = "applications.txt";

    void startSession(User* user);

public:
    Platform();
    ~Platform();

    // Prevent copying to maintain single ownership
    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;

    // Core System Lifecycle
    void run();
    void registerUser();
    void loginUser();
    void logoutUser();

    // Factory Method for polymorphic User instantiation
    std::unique_ptr<User> createUser(int id, UserRole role, const std::string& name,
                                     const std::string& email, const std::string& password);

    // Persistence Layer (pipe-delimited text files)
    void loadData();
    void saveData();

    // Client Workflows
    void postJob(int clientId);
    void viewClientJobs(int clientId) const;
    void viewApplicantsForJob(int clientId);
    void hireFreelancer(int clientId);
    void markJobComplete(int clientId);
    void reviewCompletedJob(int clientId);

    // Freelancer Workflows
    void browseOpenJobs() const;
    void searchJobsByKeyword() const;
    void applyForJob(int freelancerId);
    void viewFreelancerApplications(int freelancerId) const;
    void viewFreelancerReviews(int freelancerId) const;

    // Review Delegation Wrappers
    bool hasReviewForJob(int jobId) const;
    bool submitReview(int clientId, int jobId, int rating, const std::string& rawComment);
    std::vector<Review> getReviewsForFreelancer(int freelancerId, int page, int pageSize,
                                                int& totalCount, int& totalPages) const;
    RatingSummary getRatingSummaryForFreelancer(int freelancerId) const;

    // Administrator Workflows
    void viewAllUsers() const;
    void viewAllJobs() const;
    void viewAllApplications() const;
    void removeUser(int adminId);

    // Entity Lookups & Authorization Helpers
    User* findUserById(int id) const;
    User* findUserByEmail(const std::string& email) const;
    Job* findJobById(int id);
    const Job* findJobById(int id) const;
    bool isUserInRole(int userId, UserRole role) const;

    // Input Validation Hardening Helpers
    static int getValidatedInt(const std::string& prompt,
                               int minVal = std::numeric_limits<int>::min(),
                               int maxVal = std::numeric_limits<int>::max());
    static double getValidatedPositiveDouble(const std::string& prompt);
    static std::string getValidatedLine(const std::string& prompt, bool allowPipe = false);
};

#endif // CAMPUSGIG_PLATFORM_H
